# Project progress

**Last updated:** 2026-12-23

## Completed

- Preserved the original repository state in `backup-before-agent` at `6dd968ef617f7220f69f946da3f5ad9d1388ddf3`.
- Built a dependency-free C++17 simulation library and CLI, custom synthetic CSV scenario loader, table/CSV exports, strict parser bounds, and installable CMake package.
- Added independent per-option random streams, summary statistics, input validation, and streaming scenario-file limits.
- Added CLI version assertion, duplicate and out-of-range argument checks, statistical formula assertions, seed sensitivity, BOM/CRLF/no-final-newline parser tests, and locale-independent table/CSV output.
- Added external CMake consumer verification using `find_package(PULSE)`.
- Previous implementation commits include `a7041ec`, `a02daba`, `9422d8e`, `43be954`, `4172df3`, `52e0343`, `209b0ac`, `e60db48`, `685e841`.
- Hosted CI run `51233443611` passed for commit `685e841` on Ubuntu and Windows:
  - Fresh checkout, CMake configure, and build passed.
  - All 16 CTest cases passed on each platform. The unit harness covers 14 simulator test groups.
  - Package installation passed.
  - Independent installed-package consumer configure, build, and test passed.
- Earlier hosted CI runs `51230623253` and `51230147010` also passed the v0.3.1 cross-platform implementation and package-consumer pipeline.

## Decisions and constraints

- All data remains fictional. No clinical protocol, diagnosis, medication, dose, patient data, or treatment recommendation is included.
- Scenario CSV is local-only and capped at 64 KiB and 1 KiB per line.
- Numeric table and CSV formatting uses the classic C++ locale to keep decimal separators stable.
- No paid services, secrets, production resources, visibility settings, or license changes were made.
- The GitHub integration does not expose tag creation. The backup branch remains the preserved original state.
- GitHub Actions performs fresh hosted checkouts. A separate local clone is unavailable in the execution container due GitHub DNS/network restrictions.
- No hosted deployment is appropriate for this local synthetic-only CLI.

## Pending work

- Create the requested backup tag when a supported tag-creation path is available.
