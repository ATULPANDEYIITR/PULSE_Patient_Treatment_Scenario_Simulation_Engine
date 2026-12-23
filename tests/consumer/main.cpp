#include <pulse/simulator.hpp>
int main() {
    const pulse::Scenario scenario = pulse::make_synthetic_demo_scenario();
    const pulse::SimulationConfig config{25, 42};
    const auto results = pulse::run_simulation(scenario, config);
    return results.size() == scenario.strategies.size() ? 0 : 1;
}
