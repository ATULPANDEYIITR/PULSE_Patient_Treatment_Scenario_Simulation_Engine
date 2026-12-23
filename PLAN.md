# PULSE implementation plan

## Purpose and safety boundary

Build a deterministic, testable C++17 engine for exploring fictional scenario structures. The built-in and user-provided examples use arbitrary synthetic indices and generic option identifiers only. The software does not encode clinical protocols, medication names, doses, diagnostic rules, patient-specific recommendations, or real outcome estimates. It is not suitable for clinical use.

## Definition of done

- [x] Preserve the initial repository state in a backup branch.
- [x] Define and document a synthetic-only scope and explicit clinical-use restrictions.
- [x] Provide a dependency-free C++17 simulation library and command-line interface.
- [x] Validate identifiers, numeric ranges, option counts, seeds, and iteration limits.
- [x] Make option-specific seeded runs reproducible and independent of option ordering.
- [x] Provide table and CSV simulation output with clearly described statistics.
- [x] Load bounded user-supplied synthetic scenario CSV files with strict parsing and validation.
- [x] Enforce file and line-size limits while reading scenario input.
- [x] Support UTF-8 BOM, CRLF, and final lines without a trailing newline.
- [x] Keep numeric table/CSV output independent of process locale.
- [x] Verify statistical formulas and seed sensitivity with regression tests.
- [x] Add unit, CLI integration, and installed-package consumer tests.
- [x] Export the library, headers, and CMake package configuration.
- [x] Pass all 16 hosted CTest cases on Ubuntu and Windows.
- [x] Pass installed-package consumer configure, build, and test on Ubuntu and Windows.
- [x] Verify CLI version output matches the CMake project version.
- [x] Document architecture, build, execution, scenario format, installation, security, and troubleshooting.
- [x] Run fresh hosted checkouts and complete build, test, installation, and consumer workflows on Ubuntu and Windows.
- [ ] Create and push the requested `backup-before-agent` Git tag (the available GitHub connector does not expose tag creation; the backup branch is present).

## Technical decisions

- C++17 and CMake are retained from the starter repository.
- The application uses only the C++ standard library. No third-party runtime dependencies are needed.
- Each option uses an independent seeded pseudorandom stream derived from the option identifier and base seed.
- Scenario CSV is deliberately unquoted and strict, with byte-by-byte file, line, and option-count limits.
- Output uses the classic C++ locale so numeric CSV columns always use a decimal period.
- The application remains local. No network client, patient data store, telemetry, clinical model, or hosted service is included.
- Simulation outputs are descriptive only. The program does not rank options or recommend an option.
