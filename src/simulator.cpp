#include "pulse/simulator.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

namespace pulse {
namespace {

bool is_valid_identifier(const std::string& value) {
    if (value.empty() || value.size() > 64) {
        return false;
    }

    for (const unsigned char character : value) {
        const bool valid = (character >= 'a' && character <= 'z') ||
                           (character >= 'A' && character <= 'Z') ||
                           (character >= '0' && character <= '9') ||
                           character == '_' || character == '-';
        if (!valid) {
            return false;
        }
    }
    return true;
}

bool is_finite_in_range(const double value, const double minimum, const double maximum) {
    return std::isfinite(value) && value >= minimum && value <= maximum;
}

StrategyResult simulate_strategy(
    const Scenario& scenario,
    const Strategy& strategy,
    const SimulationConfig& config,
    std::mt19937& generator) {
    std::normal_distribution<double> noise(0.0,
        strategy.variability == 0.0 ? 1.0 : strategy.variability);
    double mean = 0.0;
    double sum_squared_deviations = 0.0;

    for (std::size_t index = 1; index <= config.iterations; ++index) {
        const double variation = strategy.variability == 0.0 ? 0.0 : noise(generator);
        const double simulated_index = std::clamp(
            scenario.baseline_index + strategy.expected_delta + variation,
            0.0,
            100.0);

        const double delta = simulated_index - mean;
        mean += delta / static_cast<double>(index);
        const double delta_after_update = simulated_index - mean;
        sum_squared_deviations += delta * delta_after_update;
    }

    const double variance = config.iterations > 1
        ? sum_squared_deviations / static_cast<double>(config.iterations - 1)
        : 0.0;
    const double standard_deviation = std::sqrt(std::max(0.0, variance));
    const double margin = 1.96 * standard_deviation /
                          std::sqrt(static_cast<double>(config.iterations));

    return StrategyResult{
        strategy.id,
        mean,
        standard_deviation,
        std::max(0.0, mean - margin),
        std::min(100.0, mean + margin),
        strategy.resource_units,
        config.iterations};
}

}  // namespace

Scenario make_synthetic_demo_scenario() {
    return Scenario{
        "synthetic_demo_case",
        50.0,
        {
            {"option_alpha", 4.0, 3.0, 6.0},
            {"option_beta", 6.0, 6.0, 8.0},
            {"option_gamma", 2.5, 1.5, 4.0},
        }};
}

void validate_scenario(const Scenario& scenario) {
    if (!is_valid_identifier(scenario.id)) {
        throw std::invalid_argument("scenario id must be 1-64 letters, digits, '_' or '-'.");
    }
    if (!is_finite_in_range(scenario.baseline_index, 0.0, 100.0)) {
        throw std::invalid_argument("baseline index must be finite and between 0 and 100.");
    }
    if (scenario.strategies.empty() || scenario.strategies.size() > 12) {
        throw std::invalid_argument("scenario must contain between 1 and 12 options.");
    }

    std::set<std::string> identifiers;
    for (const Strategy& strategy : scenario.strategies) {
        if (!is_valid_identifier(strategy.id)) {
            throw std::invalid_argument("option id must be 1-64 letters, digits, '_' or '-'.");
        }
        if (!identifiers.insert(strategy.id).second) {
            throw std::invalid_argument("option ids must be unique within a scenario.");
        }
        if (!is_finite_in_range(strategy.expected_delta, -100.0, 100.0)) {
            throw std::invalid_argument("option delta must be finite and between -100 and 100.");
        }
        if (!is_finite_in_range(strategy.variability, 0.0, 25.0)) {
            throw std::invalid_argument("option variability must be finite and between 0 and 25.");
        }
        if (!is_finite_in_range(strategy.resource_units, 0.0, 10'000.0)) {
            throw std::invalid_argument("resource units must be finite and between 0 and 10000.");
        }
    }
}

void validate_config(const SimulationConfig& config) {
    if (config.iterations == 0 || config.iterations > kMaxIterations) {
        throw std::invalid_argument("iterations must be between 1 and 1000000.");
    }
}

std::vector<StrategyResult> run_simulation(
    const Scenario& scenario,
    const SimulationConfig& config) {
    validate_scenario(scenario);
    validate_config(config);

    std::mt19937 generator(config.seed);
    std::vector<StrategyResult> results;
    results.reserve(scenario.strategies.size());
    for (const Strategy& strategy : scenario.strategies) {
        results.push_back(simulate_strategy(scenario, strategy, config, generator));
    }
    return results;
}

std::string format_results(const std::vector<StrategyResult>& results) {
    std::ostringstream output;
    output << std::fixed << std::setprecision(2);
    output << std::left << std::setw(18) << "Option"
           << std::right << std::setw(12) << "Mean index"
           << std::setw(12) << "Std. dev."
           << std::setw(25) << "95% interval"
           << std::setw(15) << "Resource units" << '\n';
    output << std::string(82, '-') << '\n';

    for (const StrategyResult& result : results) {
        output << std::left << std::setw(18) << result.strategy_id
               << std::right << std::setw(12) << result.mean_index
               << std::setw(12) << result.standard_deviation
               << std::setw(11) << result.confidence_interval_low
               << " - " << std::setw(10) << result.confidence_interval_high
               << std::setw(15) << result.mean_resource_units << '\n';
    }
    return output.str();
}

}  // namespace pulse
