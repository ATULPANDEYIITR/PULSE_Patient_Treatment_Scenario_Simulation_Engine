# PULSE Patient Treatment Scenario Simulation Engine

PULSE is a dependency-free C++17 command-line framework for exploring **fictional treatment-scenario structures** through reproducible Monte Carlo simulation. The repository ships with a synthetic demonstration scenario and generic option labels.

> **Important safety notice:** PULSE is an educational software demonstration, not a medical device or clinical decision-support system. Its inputs and outputs are arbitrary and have no clinical meaning. It must not be used to diagnose, select, prescribe, prioritize, or monitor treatment, or to make decisions about an actual person. Do not enter patient information or protected health information.

## What it does

- Models a fictional scenario using a baseline index and generic options.
- Runs seeded simulations with a separate deterministic random stream for each option.
- Produces means, sample standard deviations, standard errors, approximate 95% confidence intervals for the mean, observed minimum/maximum values, and abstract resource units.
- Emits human-readable tables or machine-readable CSV.
- Validates identifiers, numeric ranges, duplicate IDs, option counts, seeds, and iteration limits.
- Includes unit tests, CLI integration tests, and cross-platform CI.

The engine does not rank options, select a winner, or make a recommendation. Built-in values are placeholders for software testing, not estimates derived from clinical evidence.

## Requirements

- CMake 3.20 or newer
- A C++17-compatible compiler (GCC, Clang, or MSVC)
- Git, if cloning the repository

There are no third-party runtime dependencies, API keys, database requirements, or required environment variables.

## Build

### Linux or macOS

```bash
git clone https://github.com/ATULPANDEYIITR/PULSE_Patient_Treatment_Scenario_Simulation_Engine.git
cd PULSE_Patient_Treatment_Scenario_Simulation_Engine
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

### Windows PowerShell

```powershell
git clone https://github.com/ATULPANDEYIITR/PULSE_Patient_Treatment_Scenario_Simulation_Engine.git
Set-Location PULSE_Patient_Treatment_Scenario_Simulation_Engine
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

The executable is `build/pulse` on Linux/macOS and `build/Release/pulse.exe` with a typical multi-configuration Windows generator.

## Run

Linux/macOS:

```bash
./build/pulse --help
./build/pulse --version
./build/pulse validate
./build/pulse demo --iterations 10000 --seed 42
./build/pulse demo --iterations 10000 --seed 42 --format csv > results.csv
```

Windows PowerShell:

```powershell
.\build\Release\pulse.exe --help
.\build\Release\pulse.exe --version
.\build\Release\pulse.exe validate
.\build\Release\pulse.exe demo --iterations 10000 --seed 42
.\build\Release\pulse.exe demo --iterations 10000 --seed 42 --format csv 2>$null | Set-Content results.csv
```

Running `pulse` without a command is equivalent to `pulse demo`.

### Command options

| Option | Meaning | Default / limit |
|---|---|---|
| `demo` | Run the built-in fictional demonstration | Default command |
| `validate` | Validate the built-in scenario and settings | No simulation |
| `--iterations N` | Samples per generic option | 10,000; range 1-1,000,000 |
| `--seed N` | Reproducible base seed | 42; range 0-4,294,967,295 |
| `--format table` | Human-readable output | Default |
| `--format csv` | CSV output for analysis tools | Available for `demo` |
| `--version` | Print application version | - |
| `--help`, `-h` | Print usage information | - |

Each option receives a deterministic pseudorandom stream derived from the base seed and its identifier. Reordering the options therefore does not change an option's results. With the same binary, inputs, and seed, a run is repeatable on the same standard-library implementation. Exact random sequences are not guaranteed to match across different C++ standard-library implementations.

### Understanding the statistics

- **Mean index:** average simulated index across the requested iterations.
- **Standard deviation:** sample spread of simulated indices.
- **Standard error:** estimated sampling uncertainty of the mean.
- **95% CI for mean:** approximate normal interval, calculated as mean ± 1.96 × standard error and bounded to the index range. It describes Monte Carlo uncertainty around the estimated mean, not the range of possible individual outcomes or any clinical uncertainty.
- **Minimum / maximum:** lowest and highest simulated indices observed in this run.
- **Resource units:** the fixed, arbitrary resource value configured for the fictional option.

These statistics describe the mathematical behavior of the synthetic model only.

## Test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

On Windows, use `ctest --test-dir build -C Release --output-on-failure`.

CTest covers scenario validation, reproducibility, option-order independence, bounded results, deterministic options, single-iteration behavior, table/CSV formats, CLI help/version, a demo run, and invalid arguments.

## Install

The build exports the `pulse` executable, the `pulse_core` library, public headers, and a CMake targets file.

```bash
cmake --install build --prefix install
```

Installed files are placed under `install/bin`, `install/lib`, and `install/include` (platform-specific library naming may vary). The exported CMake targets are available through `PULSE::pulse` and `PULSE::pulse_core`.

## Architecture

```text
.
├── .github/workflows/ci.yml
├── include/pulse/simulator.hpp
├── src/simulator.cpp
├── tests/test_simulator.cpp
├── main.cpp
├── CMakeLists.txt
├── PLAN.md
├── PROGRESS.md
├── CHANGELOG.md
├── SECURITY.md
└── .env.example
```

`pulse_core` contains public scenario/result types, validation, simulation, and output formatting. The `pulse` executable parses CLI arguments and prints results. `pulse_tests` verifies core behavior without an external test framework.

## Configuration

The current release accepts configuration through command-line arguments only. `.env.example` is informational; there are no environment variables, credentials, network connections, persistent storage, or telemetry.

Scenario and option parameters are compiled into the synthetic demonstration. Never add real patient data.

## CI

GitHub Actions runs configure, build, and CTest on Ubuntu and Windows for pushes to `main`, pull requests, and manual workflow dispatch. The workflow uses read-only repository permissions and treats compiler warnings as errors.

## Deployment

This release is a local command-line simulator. It has no web server, hosted API, or patient-facing interface, so no hosted deployment is configured. Deploying a clinical system is outside this project's scope and would require independent clinical, privacy, safety, regulatory, security, and operational review.

## Troubleshooting

- **CMake reports an old version:** install CMake 3.20 or newer and verify with `cmake --version`.
- **No C++ compiler is found:** install a C++17-capable compiler and ensure it is on `PATH`.
- **The executable is not found on Windows:** check `build/Release/pulse.exe`; multi-configuration generators place Release binaries in that directory.
- **CTest cannot find the executable:** build the project before running CTest.
- **An argument is rejected:** use `pulse --help`; iteration counts must be 1-1,000,000, seed values must fit in an unsigned 32-bit integer, and each option may be supplied only once.
- **A run differs on another platform:** pseudorandom distribution implementations can vary between C++ standard libraries. Reproducibility is intended for a fixed toolchain and seed, not bit-for-bit cross-platform parity.

## License

No license has been added or changed. All rights remain with their respective holders unless a license is added by the repository owner.
