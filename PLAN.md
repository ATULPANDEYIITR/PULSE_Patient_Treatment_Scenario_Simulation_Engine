# PULSE implementation plan

## Purpose and safety boundary

Build a deterministic, testable C++17 engine for exploring fictional patient-treatment scenario structures. The delivered demonstration uses arbitrary synthetic indices and generic option identifiers only. It does not encode clinical protocols, medication names, doses, diagnostic rules, patient-specific recommendations, or real outcome estimates. It is not suitable for clinical use.

## Definition of done

- [x] Preserve the initial repository state in a backup branch.
- [x] Define and document a synthetic-only scope and explicit clinical-use restrictions.
- [x] Provide a dependency-free C++17 simulation library and command-line interface.
- [x] Validate identifiers, numeric ranges, option counts, seeds, and iteration limits.
- [x] Make seeded runs reproducible and bound simulated indices to the documented range.
- [x] Add unit and command-line integration tests.
- [x] Add cross-platform GitHub Actions build and test automation.
- [x] Document architecture, build, execution, configuration, and troubleshooting.
- [ ] Create and push the requested `backup-before-agent` Git tag (the available GitHub connector does not expose tag creation; the backup branch is present).
- [ ] Run a fresh network clone and verify hosted CI (outbound GitHub access is unavailable in this execution environment).
- [ ] Deploy a hosted clinical service (intentionally out of scope; the project is a local synthetic simulator and has no safe clinical deployment basis).

## Milestones

1. **Core engine:** typed scenario model, validation, reproducible simulation, CLI, and tests.
2. **Engineering quality:** compiler warnings, CTest integration, CI, and repository hygiene.
3. **Documentation:** setup, usage, limitations, security, changelog, and session progress.
4. **External verification:** fresh clone, hosted CI confirmation, release tag, and any future deployment only after appropriate non-clinical requirements are defined.

## Technical decisions

- C++17 and CMake are retained from the starter repository.
- The application uses only the C++ standard library. No third-party runtime dependencies are needed.
- One built-in synthetic scenario is provided so the project runs without credentials, external data, or environment configuration.
- Simulation outputs are descriptive only. The program does not rank strategies or recommend an option.
