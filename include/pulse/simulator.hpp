#ifndef PULSE_SIMULATOR_HPP
#define PULSE_SIMULATOR_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace pulse {

constexpr std::size_t kMaxIterations = 1'000'000;
constexpr std::size_t kMaxStrategies = 12;

struct Strategy {
    std::string id;
    double expected_delta;
    double variability;
    double resource_units;
};

struct Scenario {
    std::string id;
    double baseline_index;
    std::vector<Strategy> strategies;
};

struct SimulationConfig {
    std::size_t iterations = 10'000;
    std::uint32_t seed = 42;
};

struct StrategyResult {
    std::string strategy_id;
    double mean_index = 0.0;
    double standard_deviation = 0.0;
    double standard_error = 0.0;
    double confidence_interval_low = 0.0;
    double confidence_interval_high = 0.0;
    double minimum_index = 0.0;
    double maximum_index = 0.0;
    double mean_resource_units = 0.0;
    std::size_t iterations = 0;
};

Scenario make_synthetic_demo_scenario();
Scenario load_scenario_csv(const std::string& path);
void validate_scenario(const Scenario& scenario);
void validate_config(const SimulationConfig& config);
std::vector<StrategyResult> run_simulation(
    const Scenario& scenario,
    const SimulationConfig& config);
std::string format_results(const std::vector<StrategyResult>& results);
std::string format_results_csv(const std::vector<StrategyResult>& results);

}  // namespace pulse

#endif  // PULSE_SIMULATOR_HPP
