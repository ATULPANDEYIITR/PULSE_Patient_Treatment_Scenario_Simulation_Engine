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
#define PULSE_VERSION "0.1.0"
#endif

namespace {

struct Arguments {
    std::string command = "demo";
    pulse::SimulationConfig config;
    bool help = false;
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

    for (int index = 1; index < argc; ++index) {
        const std::string_view argument(argv[index]);
        if (argument == "--help" || argument == "-h") {
            arguments.help = true;
        } else if (argument == "demo" || argument == "validate") {
            if (command_seen) {
                throw std::invalid_argument("only one command may be supplied.");
            }
            arguments.command = std::string(argument);
            command_seen = true;
        } else if (argument == "--iterations" || argument == "--seed") {
            if (index + 1 >= argc) {
                throw std::invalid_argument(std::string(argument) + " requires a value.");
            }
            const unsigned long long value = parse_unsigned(argv[++index], std::string(argument));
            if (argument == "--iterations") {
                if (value > static_cast<unsigned long long>(pulse::kMaxIterations)) {
                    throw std::invalid_argument("iterations must be between 1 and 1000000.");
                }
                arguments.config.iterations = static_cast<std::size_t>(value);
            } else {
                if (value > static_cast<unsigned long long>(std::numeric_limits<std::uint32_t>::max())) {
                    throw std::invalid_argument("seed must be between 0 and 4294967295.");
                }
                arguments.config.seed = static_cast<std::uint32_t>(value);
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
        << "  " << executable << " [demo] [--iterations N] [--seed N]\n"
        << "  " << executable << " validate\n"
        << "  " << executable << " --help\n\n"
        << "Commands:\n"
        << "  demo       Run the built-in fictional demonstration (default).\n"
        << "  validate   Validate the built-in demonstration scenario and defaults.\n\n"
        << "Options:\n"
        << "  --iterations N  Simulation samples per option (1-1000000; default 10000).\n"
        << "  --seed N        Reproducible random seed (0-4294967295; default 42).\n"
        << "  --help, -h      Show this help.\n\n"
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

        const pulse::Scenario scenario = pulse::make_synthetic_demo_scenario();
        pulse::validate_scenario(scenario);
        pulse::validate_config(arguments.config);

        if (arguments.command == "validate") {
            std::cout << "Synthetic scenario and simulation settings are valid.\n";
            return 0;
        }

        const std::vector<pulse::StrategyResult> results =
            pulse::run_simulation(scenario, arguments.config);
        std::cout << "PULSE synthetic scenario simulation engine " << PULSE_VERSION << "\n"
                  << "SIMULATION ONLY: fictional inputs and arbitrary index units; no clinical meaning.\n"
                  << "Scenario: " << scenario.id << " | baseline index: "
                  << scenario.baseline_index << "\n"
                  << "Iterations per option: " << arguments.config.iterations
                  << " | seed: " << arguments.config.seed << "\n\n"
                  << pulse::format_results(results)
                  << "\nResults are illustrative model outputs, not predictions or recommendations.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 2;
    }
}
