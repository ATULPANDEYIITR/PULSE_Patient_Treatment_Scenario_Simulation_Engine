# PULSE Patient Treatment Scenario Simulation Engine

PULSE is a small, dependency-free C++17 command-line framework for exploring **fictional treatment-scenario structures** through reproducible Monte Carlo simulation. The repository currently ships with one synthetic demonstration scenario and generic option labels.

> **Important safety notice:** PULSE is an educational software demonstration, not a medical device or clinical decision-support system. Its inputs and outputs are arbitrary and have no clinical meaning. It must not be used to diagnose, select, prescribe, prioritize, or monitor treatment, or to make decisions about an actual person. Do not enter patient information or protected health information.

## What it does

- Models a scenario using a baseline index and a set of generic options.
- Runs seeded simulations with configurable iteration counts.
- Applies bounded random variation and keeps the simulated index in the range 0-100.
- Reports descriptive means, sample standard deviations, approximate 95% intervals, and abstract resource units.
- Validates identifiers, numeric ranges, duplicate option IDs, option counts, seeds, and iteration limits.
- Includes unit tests and command-line integration tests.

The engine does not rank options, select a winner, or make a recommendation. The built-in values are placeholders for software testing only, not estimates derived from clinical evidence.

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
./build/pulse validate
./build/pulse demo --iterations 10000 --seed 42
```

Windows PowerShell:

```powershell
.\build\Release\pulse.exe --help
.\build\Release\pulse.exe validate
.\build\Release\pulse.exe demo --iterations 10000 --seed 42
```

Running `pulse` without a command is equivalent to `pulse demo`.

### Command options

| Option | Meaning | Default / limit |
|---|---|---|
| `demo` | Run the built-in fictional demonstration | Default command |
| `validate` | Validate the built-in scenario and default settings | No simulation |
| `--iterations N` | Samples per generic option | 10,000; range 1-1,000,000 |
| `--seed N` | Seed for repeatable pseudorandom sampling | 42; range 0-4,294,967,295 |
| `--help`, `-h` | Print usage information | - |

A run with the same binary, options, and seed produces the same output on the same standard-library implementation. Exact random sequences are not guaranteed to match across different standard-library implementations.

## Test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

On Windows, use `ctest --test-dir build -C Release --output-on-failure`.

The suite checks scenario validation, deterministic runs, bounds, zero-variability behavior, result formatting, CLI help and validation, a demo run, and rejection of invalid iteration counts.

## Architecture

```text
.
├── .github/workflows/ci.yml   # Linux and Windows build/test automation
├── include/pulse/
│   └── simulator.hpp          # Public scenario and result types
├── src/
│   └── simulator.cpp          # Validation and simulation implementation
├── tests/
│   └── test_simulator.cpp     # Dependency-free unit tests
├── main.cpp                   # CLI entry point
├── CMakeLists.txt
├── PLAN.md
├── PROGRESS.md
├── CHANGELOG.md
├── SECURITY.md
└── .env.example
```

`pulse_core` contains the simulation library. The `pulse` executable validates arguments and scenarios, calls the library, and prints a summary. The `pulse_tests` target exercises the library without an external test framework. CTest also invokes the executable for basic integration checks.

## Configuration

The current version accepts configuration through command-line arguments only. `.env.example` is intentionally informational: there are no environment variables, credentials, network connections, persistent storage, or telemetry in this release.

Scenario and option parameters are currently compiled into the synthetic demo. Extending the engine with external scenario files would require a separately reviewed input format, privacy controls, and additional validation. Never add real patient data.

## CI

GitHub Actions runs configure, build, and CTest on Ubuntu and Windows for pushes to `main`, pull requests, and manual workflow dispatch. The workflow requests read-only repository contents permission and uses no external service credentials.

## Deployment

This release is a local command-line simulator. It has no web server, hosted API, or patient-facing interface, so no hosted deployment is configured. Deploying a clinical system is outside this project's current scope and would require independent clinical, privacy, safety, security, regulatory, and operational review.

## Troubleshooting

- **CMake reports an old version:** install CMake 3.20 or newer and verify with `cmake --version`.
- **No C++ compiler is found:** install a C++17-capable compiler and ensure it is on `PATH`.
- **The executable is not found on Windows:** check `build/Release/pulse.exe`; multi-configuration generators place Release binaries in that directory.
- **CTest cannot find the executable:** build the project before running CTest.
- **An argument is rejected:** use `pulse --help`; iteration counts must be 1-1,000,000 and the seed must fit in an unsigned 32-bit integer.
- **A run differs on another platform:** pseudorandom distribution implementations can vary between C++ standard libraries. Reproducibility is intended for a fixed toolchain and seed, not bit-for-bit cross-platform parity.

## License

No license has been added or changed. All rights remain with their respective holders unless a license is added by the repository owner.
