#include "pulse/simulator.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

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
        require(first[index].iterations == config.iterations, "iteration count should be retained");
    }
}

void test_results_stay_in_valid_bounds() {
    pulse::Scenario scenario{"upper-bound-case", 100.0, {{"bounded_option", 100.0, 5.0, 1.0}}};
    const auto results = pulse::run_simulation(scenario, pulse::SimulationConfig{250, 9});
    require(results.size() == 1, "single option should produce one result");
    require(results.front().mean_index == 100.0, "simulated index should be clamped at 100");
    require(results.front().confidence_interval_low >= 0.0, "interval lower bound should be non-negative");
    require(results.front().confidence_interval_high <= 100.0, "interval upper bound should not exceed 100");
}

void test_zero_variability_is_deterministic() {
    pulse::Scenario scenario{"fixed-case", 20.0, {{"fixed_option", 5.0, 0.0, 2.0}}};
    const auto results = pulse::run_simulation(scenario, pulse::SimulationConfig{50, 1});
    require(results.front().mean_index == 25.0, "zero variability should preserve the fixed score");
    require(results.front().standard_deviation == 0.0, "zero variability should have zero deviation");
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
}

void test_invalid_iteration_counts_are_rejected() {
    require_throws([] { pulse::validate_config(pulse::SimulationConfig{0, 1}); },
                   "zero iterations must be rejected");
    require_throws([] { pulse::validate_config(pulse::SimulationConfig{pulse::kMaxIterations + 1, 1}); },
                   "too many iterations must be rejected");
}

void test_formatted_results_contain_labels() {
    const auto results = pulse::run_simulation(
        pulse::make_synthetic_demo_scenario(), pulse::SimulationConfig{10, 42});
    const std::string formatted = pulse::format_results(results);
    require(formatted.find("Mean index") != std::string::npos, "formatted output should include mean label");
    require(formatted.find("option_alpha") != std::string::npos, "formatted output should include option ids");
}

}  // namespace

int main() {
    try {
        test_default_scenario_is_valid();
        test_results_are_reproducible();
        test_results_stay_in_valid_bounds();
        test_zero_variability_is_deterministic();
        test_invalid_scenarios_are_rejected();
        test_invalid_iteration_counts_are_rejected();
        test_formatted_results_contain_labels();
        std::cout << "All 7 simulator test groups passed.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }
}
