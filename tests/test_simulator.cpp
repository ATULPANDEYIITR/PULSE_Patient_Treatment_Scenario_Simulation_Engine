#include "pulse/simulator.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#ifndef PULSE_TEST_DATA_DIR
#error "PULSE_TEST_DATA_DIR must be defined by CMake"
#endif

namespace {

void require(const bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Function>
void require_throws(Function function, const std::string& message) {
    bool threw = false;
    try {
        function();
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    require(threw, message);
}

class TemporaryCsvFile {
public:
    explicit TemporaryCsvFile(const std::string& suffix) {
        const auto ticks = std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = std::filesystem::temp_directory_path() /
                ("pulse-test-" + std::to_string(ticks) + "-" + suffix + ".csv");
    }
    ~TemporaryCsvFile() {
        std::error_code error;
        std::filesystem::remove(path_, error);
    }
    const std::filesystem::path& path() const { return path_; }
private:
    std::filesystem::path path_;
};

const pulse::StrategyResult& find_result(
    const std::vector<pulse::StrategyResult>& results,
    const std::string& id) {
    const auto found = std::find_if(results.begin(), results.end(),
        [&id](const pulse::StrategyResult& result) { return result.strategy_id == id; });
    if (found == results.end()) {
        throw std::runtime_error("expected result was not found: " + id);
    }
    return *found;
}

void test_default_scenario_is_valid() {
    const pulse::Scenario scenario = pulse::make_synthetic_demo_scenario();
    pulse::validate_scenario(scenario);
    require(scenario.strategies.size() == 3, "default scenario should expose three fictional options");
}

void test_results_are_reproducible() {
    const pulse::Scenario scenario = pulse::make_synthetic_demo_scenario();
    const pulse::SimulationConfig config{2'000, 1234};
    const auto first = pulse::run_simulation(scenario, config);
    const auto second = pulse::run_simulation(scenario, config);
    require(first.size() == scenario.strategies.size(), "one result should be produced per option");
    for (std::size_t index = 0; index < first.size(); ++index) {
        require(first[index].strategy_id == second[index].strategy_id, "result order should be stable");
        require(first[index].mean_index == second[index].mean_index, "same seed should reproduce mean");
        require(first[index].standard_deviation == second[index].standard_deviation,
                "same seed should reproduce deviation");
        require(first[index].standard_error == second[index].standard_error,
                "same seed should reproduce standard error");
        require(first[index].iterations == config.iterations, "iteration count should be retained");
    }
}

void test_option_results_do_not_depend_on_vector_order() {
    pulse::Scenario original = pulse::make_synthetic_demo_scenario();
    pulse::Scenario reversed = original;
    std::reverse(reversed.strategies.begin(), reversed.strategies.end());
    const pulse::SimulationConfig config{1'500, 98765};

    const auto original_results = pulse::run_simulation(original, config);
    const auto reversed_results = pulse::run_simulation(reversed, config);
    for (const auto& result : original_results) {
        const auto& reordered = find_result(reversed_results, result.strategy_id);
        require(result.mean_index == reordered.mean_index,
                "an option result must not change when options are reordered");
        require(result.standard_deviation == reordered.standard_deviation,
                "option deviation must not depend on vector order");
    }
}

void test_results_stay_in_valid_bounds_and_report_ranges() {
    pulse::Scenario scenario{"upper-bound-case", 100.0, {{"bounded_option", 100.0, 5.0, 1.0}}};
    const auto results = pulse::run_simulation(scenario, pulse::SimulationConfig{250, 9});
    require(results.size() == 1, "single option should produce one result");
    require(results.front().mean_index == 100.0, "simulated index should be clamped at 100");
    require(results.front().minimum_index >= 0.0, "minimum should be non-negative");
    require(results.front().maximum_index <= 100.0, "maximum should not exceed 100");
    require(results.front().minimum_index <= results.front().maximum_index,
            "minimum must not exceed maximum");
    require(results.front().confidence_interval_low >= 0.0, "interval lower bound should be non-negative");
    require(results.front().confidence_interval_high <= 100.0, "interval upper bound should not exceed 100");
    require(results.front().standard_error >= 0.0, "standard error should be non-negative");
}

void test_zero_variability_is_deterministic() {
    pulse::Scenario scenario{"fixed-case", 20.0, {{"fixed_option", 5.0, 0.0, 2.0}}};
    const auto results = pulse::run_simulation(scenario, pulse::SimulationConfig{50, 1});
    require(results.front().mean_index == 25.0, "zero variability should preserve the fixed score");
    require(results.front().standard_deviation == 0.0, "zero variability should have zero deviation");
    require(results.front().standard_error == 0.0, "zero variability should have zero standard error");
    require(results.front().minimum_index == 25.0, "fixed option minimum should equal its fixed score");
    require(results.front().maximum_index == 25.0, "fixed option maximum should equal its fixed score");
}

void test_single_iteration_has_zero_estimated_spread() {
    pulse::Scenario scenario{"single-case", 40.0, {{"single_option", 1.0, 5.0, 1.0}}};
    const auto results = pulse::run_simulation(scenario, pulse::SimulationConfig{1, 7});
    require(results.front().standard_deviation == 0.0,
            "sample deviation should be zero when only one sample exists");
    require(results.front().standard_error == 0.0,
            "estimated standard error should be zero when only one sample exists");
}

void test_invalid_scenarios_are_rejected() {
    pulse::Scenario scenario = pulse::make_synthetic_demo_scenario();
    scenario.baseline_index = std::numeric_limits<double>::quiet_NaN();
    require_throws([&] { pulse::validate_scenario(scenario); }, "NaN baseline must be rejected");

    scenario = pulse::make_synthetic_demo_scenario();
    scenario.strategies.push_back(scenario.strategies.front());
    require_throws([&] { pulse::validate_scenario(scenario); }, "duplicate option ids must be rejected");

    scenario = pulse::make_synthetic_demo_scenario();
    scenario.strategies.clear();
    require_throws([&] { pulse::validate_scenario(scenario); }, "empty option list must be rejected");

    scenario = pulse::make_synthetic_demo_scenario();
    scenario.id = "invalid scenario id";
    require_throws([&] { pulse::validate_scenario(scenario); }, "scenario IDs with spaces must be rejected");

    scenario = pulse::make_synthetic_demo_scenario();
    scenario.strategies.front().expected_delta = std::numeric_limits<double>::infinity();
    require_throws([&] { pulse::validate_scenario(scenario); }, "infinite option delta must be rejected");

    scenario = pulse::make_synthetic_demo_scenario();
    scenario.strategies.front().variability = -0.1;
    require_throws([&] { pulse::validate_scenario(scenario); }, "negative variability must be rejected");

    scenario = pulse::make_synthetic_demo_scenario();
    scenario.strategies.front().resource_units = 10'001.0;
    require_throws([&] { pulse::validate_scenario(scenario); }, "resource values above the limit must be rejected");

    scenario = pulse::make_synthetic_demo_scenario();
    scenario.strategies.resize(pulse::kMaxStrategies + 1);
    for (std::size_t index = 0; index < scenario.strategies.size(); ++index) {
        scenario.strategies[index].id = "option_" + std::to_string(index);
    }
    require_throws([&] { pulse::validate_scenario(scenario); }, "too many options must be rejected");
}

void test_invalid_iteration_counts_are_rejected() {
    require_throws([] { pulse::validate_config(pulse::SimulationConfig{0, 1}); },
                   "zero iterations must be rejected");
    require_throws([] { pulse::validate_config(pulse::SimulationConfig{pulse::kMaxIterations + 1, 1}); },
                   "too many iterations must be rejected");
}

void test_scenario_csv_loader_and_validation() {
    const std::string base = PULSE_TEST_DATA_DIR;
    const pulse::Scenario scenario = pulse::load_scenario_csv(
        base + "/examples/synthetic_scenario.csv");
    require(scenario.id == "synthetic_custom_demo", "CSV loader should retain the scenario id");
    require(scenario.baseline_index == 48.0, "CSV loader should parse the baseline index");
    require(scenario.strategies.size() == 2, "CSV loader should parse each fictional option");
    require(scenario.strategies[0].id == "option_delta", "CSV loader should retain option IDs");
    require_throws([&] { pulse::load_scenario_csv(base + "/tests/fixtures/invalid_header.csv"); },
                   "invalid CSV headers must be rejected");
    require_throws([&] { pulse::load_scenario_csv(base + "/tests/fixtures/invalid_number.csv"); },
                   "invalid numeric values must be rejected");
    require_throws([&] { pulse::load_scenario_csv(base + "/tests/fixtures/invalid_quoted.csv"); },
                   "quoted CSV fields must be rejected");
    require_throws([&] { pulse::load_scenario_csv(""); }, "empty scenario paths must be rejected");
    require_throws([&] { pulse::load_scenario_csv(base + "/tests/fixtures/does-not-exist.csv"); },
                   "missing scenario files must be rejected");
}

void test_scenario_csv_loader_enforces_input_limits() {
    TemporaryCsvFile oversized_line("oversized-line");
    {
        std::ofstream output(oversized_line.path(), std::ios::binary);
        require(static_cast<bool>(output), "temporary line-limit fixture should open");
        output << std::string(1025U, 'x') << '\n';
    }
    require_throws([&] { pulse::load_scenario_csv(oversized_line.path().string()); },
                   "scenario lines above 1024 bytes must be rejected");

    TemporaryCsvFile oversized_file("oversized-file");
    {
        std::ofstream output(oversized_file.path(), std::ios::binary);
        require(static_cast<bool>(output), "temporary file-limit fixture should open");
        const std::string comment_line = "#" + std::string(1023U, 'x') + "\n";
        for (std::size_t index = 0; index < 65U; ++index) output << comment_line;
    }
    require_throws([&] { pulse::load_scenario_csv(oversized_file.path().string()); },
                   "scenario files above 64 KiB must be rejected");
}

void test_table_and_csv_formats_include_statistics() {
    const auto results = pulse::run_simulation(
        pulse::make_synthetic_demo_scenario(), pulse::SimulationConfig{10, 42});
    const std::string table = pulse::format_results(results);
    require(table.find("Std. error") != std::string::npos, "table should include standard error");
    require(table.find("95% CI for mean") != std::string::npos, "table should explain the interval");
    require(table.find("option_alpha") != std::string::npos, "table should include option ids");

    const std::string csv = pulse::format_results_csv(results);
    require(csv.find("mean_ci_95_low") != std::string::npos, "CSV should expose confidence interval fields");
    require(csv.find("option_alpha,10,") != std::string::npos, "CSV should contain a result row");
}

}  // namespace

int main() {
    try {
        test_default_scenario_is_valid();
        test_results_are_reproducible();
        test_option_results_do_not_depend_on_vector_order();
        test_results_stay_in_valid_bounds_and_report_ranges();
        test_zero_variability_is_deterministic();
        test_single_iteration_has_zero_estimated_spread();
        test_invalid_scenarios_are_rejected();
        test_invalid_iteration_counts_are_rejected();
        test_scenario_csv_loader_and_validation();
        test_scenario_csv_loader_enforces_input_limits();
        test_table_and_csv_formats_include_statistics();
        std::cout << "All 11 simulator test groups passed.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }
}
