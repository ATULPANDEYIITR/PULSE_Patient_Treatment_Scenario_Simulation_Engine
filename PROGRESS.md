# Project progress

**Last updated:** 2026-12-23

## Completed

- Preserved the original repository state in `backup-before-agent` at `6dd968ef617f7220f69f946da3f5ad9d1388ddf3`.
- Built a dependency-free C++17 simulation library and CLI, custom synthetic CSV scenario loader, table/CSV exports, strict parser bounds, and installable CMake package.
- Added independent per-option random streams, summary statistics, input validation, and streaming scenario-file limits.
- Fixed the CI consumer install prefix to be absolute and verified the full install/consumer workflow.
- Added CLI version assertion, duplicate and out-of-range argument checks, statistical formula assertions, seed sensitivity, BOM/CRLF/no-final-newline parser tests, and locale-independent table/CSV output.
- Previous implementation commits include `a7041ec`, `a02daba`, `9422d8e`, `43be954`, `4172df3`, `52e0343`, `209b0ac`, and `e60db48`.
- Hosted CI for `e60db48` passed on Ubuntu and Windows, including fresh checkout, configure, build, all 12 CTest cases, installation, and external package-consumer build/test.
- The latest documentation-only head `b42ad06` also passed hosted CI on both platforms.

## Decisions and constraints

- All data remains fictional. No clinical protocol, diagnosis, medication, dose, patient data, or treatment recommendation is included.
- Scenario CSV is local-only and capped at 64 KiB and 1 KiB per line.
- No paid services, secrets, production resources, visibility settings, or license changes were made.
- The GitHub integration does not expose tag creation. The backup branch remains the preserved original state.
- GitHub Actions performs fresh hosted checkouts. A separate local clone is unavailable in the execution container due GitHub DNS/network restrictions.
- No hosted deployment is appropriate for this local synthetic-only CLI.

## Pending verification

- Run the v0.3.2 GCC/Clang and hosted Ubuntu/Windows workflows after the changes are committed.
- Create the backup tag when a supported tag-creation path is available.
