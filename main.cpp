#include "pulse/simulator.hpp"

#include <charconv>
#include <cstdint>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#ifndef PULSE_VERSION
#define PULSE_VERSION "0.2.0"
#endif

namespace {

struct Arguments {
    std::string command = "demo";
    std::string format = "table";
    std::string scenario_path;
    pulse::SimulationConfig config;
    bool help = false;
    bool version = false;
};

unsigned long long parse_unsigned(const std::string_view text, const std::string& option) {
    if (text.empty() || text.front() == '-') {
        throw std::invalid_argument(option + " requires a non-negative integer.");
    }

    unsigned long long value = 0;
    const char* const begin = text.data();
    const char* const end = begin + text.size();
    const auto parsed = std::from_chars(begin, end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw std::invalid_argument(option + " requires a valid non-negative integer.");
    }
    return value;
}

Arguments parse_arguments(const int argc, char* argv[]) {
    Arguments arguments;
    bool command_seen = false;
    bool iterations_seen = false;
    bool seed_seen = false;
    bool format_seen = false;
    bool scenario_seen = false;

    for (int index = 1; index < argc; ++index) {
        const std::string_view argument(argv[index]);
        if (argument == "--help" || argument == "-h") {
            arguments.help = true;
        } else if (argument == "--version") {
            arguments.version = true;
        } else if (argument == "demo" || argument == "validate") {
            if (command_seen) {
                throw std::invalid_argument("only one command may be supplied.");
            }
            arguments.command = std::string(argument);
            command_seen = true;
        } else if (argument == "--iterations" || argument == "--seed" || argument == "--format" || argument == "--scenario") {
            if (index + 1 >= argc) {
                throw std::invalid_argument(std::string(argument) + " requires a value.");
            }

            const std::string_view value_text(argv[++index]);
            if (argument == "--iterations") {
                if (iterations_seen) {
                    throw std::invalid_argument("--iterations may only be supplied once.");
                }
                iterations_seen = true;
                const unsigned long long value = parse_unsigned(value_text, "--iterations");
                if (value > static_cast<unsigned long long>(pulse::kMaxIterations)) {
                    throw std::invalid_argument("iterations must be between 1 and 1000000.");
                }
                arguments.config.iterations = static_cast<std::size_t>(value);
            } else if (argument == "--seed") {
                if (seed_seen) {
                    throw std::invalid_argument("--seed may only be supplied once.");
                }
                seed_seen = true;
                const unsigned long long value = parse_unsigned(value_text, "--seed");
                if (value > static_cast<unsigned long long>(std::numeric_limits<std::uint32_t>::max())) {
                    throw std::invalid_argument("seed must be between 0 and 4294967295.");
                }
                arguments.config.seed = static_cast<std::uint32_t>(value);
            } else if (argument == "--format") {
                if (format_seen) {
                    throw std::invalid_argument("--format may only be supplied once.");
                }
                format_seen = true;
                if (value_text != "table" && value_text != "csv") {
                    throw std::invalid_argument("--format must be either 'table' or 'csv'.");
                }
                arguments.format = std::string(value_text);
            } else {
                if (scenario_seen) {
                    throw std::invalid_argument("--scenario may only be supplied once.");
                }
                scenario_seen = true;
                if (value_text.empty()) {
                    throw std::invalid_argument("--scenario requires a non-empty file path.");
                }
                arguments.scenario_path = std::string(value_text);
            }
        } else {
            throw std::invalid_argument("unknown argument: " + std::string(argument));
        }
    }
    return arguments;
}

void print_help(const char* executable) {
    std::cout
        << "PULSE synthetic scenario simulation engine " << PULSE_VERSION << "\n\n"
        << "Usage:\n"
        << "  " << executable << " [demo] [--iterations N] [--seed N] [--format table|csv] [--scenario FILE]\n"
        << "  " << executable << " validate\n"
        << "  " << executable << " --help\n"
        << "  " << executable << " --version\n\n"
        << "Commands:\n"
        << "  demo       Run the built-in fictional demonstration (default).\n"
        << "  validate   Validate the built-in demonstration scenario and defaults.\n\n"
        << "Options:\n"
        << "  --iterations N  Samples per option (1-1000000; default 10000).\n"
        << "  --seed N        Reproducible base seed (0-4294967295; default 42).\n"
        << "  --format VALUE  Output format: table (default) or csv.\n"
        << "  --scenario FILE Load a fictional scenario from the documented CSV format.\n"
        << "  --help, -h      Show this help.\n"
        << "  --version       Show version information.\n\n"
        << "This software uses synthetic values only. It is not a medical device and\n"
        << "must not be used for diagnosis, treatment selection, or patient care.\n";
}

}  // namespace

int main(const int argc, char* argv[]) {
    try {
        const Arguments arguments = parse_arguments(argc, argv);
        if (arguments.help) {
            print_help(argv[0]);
            return 0;
        }
        if (arguments.version) {
            std::cout << "PULSE " << PULSE_VERSION << '\n';
            return 0;
        }

        const pulse::Scenario scenario = arguments.scenario_path.empty()
            ? pulse::make_synthetic_demo_scenario()
            : pulse::load_scenario_csv(arguments.scenario_path);
        pulse::validate_scenario(scenario);
        pulse::validate_config(arguments.config);

        if (arguments.command == "validate") {
            std::cout << "Synthetic scenario and simulation settings are valid.\n";
            return 0;
        }

        const std::vector<pulse::StrategyResult> results =
            pulse::run_simulation(scenario, arguments.config);

        if (arguments.format == "csv") {
            std::cerr << "SIMULATION ONLY: fictional inputs and arbitrary index units; no clinical meaning.\n";
            std::cout << pulse::format_results_csv(results);
            return 0;
        }

        std::cout << "PULSE synthetic scenario simulation engine " << PULSE_VERSION << "\n"
                  << "SIMULATION ONLY: fictional inputs and arbitrary index units; no clinical meaning.\n"
                  << "Scenario: " << scenario.id << " | baseline index: "
                  << scenario.baseline_index << "\n"
                  << "Iterations per option: " << arguments.config.iterations
                  << " | seed: " << arguments.config.seed << "\n\n"
                  << pulse::format_results(results)
                  << "\nThe 95% interval describes Monte Carlo uncertainty around the mean, "
                     "not an outcome range.\n"
                  << "Results are illustrative model outputs, not predictions or recommendations.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 2;
    }
}
