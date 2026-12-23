# Changelog

## [0.3.2] - 2026-12-23

### Fixed
- Aligned the standalone CLI version fallback with the CMake project version.
- Made table and CSV decimal formatting independent of the process-wide locale.
- Expanded parser compatibility coverage for UTF-8 BOM, CRLF line endings, and files without a final newline.
- Added regression checks for the documented standard-error and confidence-interval formulas, seed sensitivity, and duplicate/out-of-range CLI arguments.
- Added an exact CLI version assertion to CTest.

## [0.3.1] - 2026-12-23

### Fixed
- Enforced scenario CSV file-size and line-size limits during byte-by-byte reads, before oversized lines can be allocated.
- Added regression coverage for oversized files and lines.
- Corrected the CI package-consumer search path to use the absolute workspace install prefix.

## [0.3.0] - 2026-12-23

### Added
- Strict CSV scenario loading for fictional inputs, with file and line size limits.
- CLI `--scenario FILE` support and validation of custom scenarios.
- Example synthetic scenario and invalid-input fixtures.
- Installable CMake package configuration and version files for `find_package(PULSE)`.
- External CMake consumer smoke test.
- Cross-platform CI steps for installation and package consumption.

## [0.2.0] - 2026-12-23

### Added
- Independent deterministic random streams per option, so option ordering does not change results.
- CSV output mode for downstream analysis.
- Standard error, observed minimum, and observed maximum statistics.
- CLI version reporting and duplicate-option rejection.
- Installable CMake library, public headers, and exported targets.
- Expanded validation and CLI integration tests.

### Changed
- Clarified that the approximate 95% interval describes uncertainty around the simulated mean, not individual outcomes.
- Promoted compiler warnings to errors in supported build configurations.

## [0.1.0] - 2026-12-23

### Added
- Dependency-free C++17 synthetic scenario simulation library and CLI.
- Input validation, bounded iteration counts, deterministic seeds, and summary statistics.
- Unit and CLI integration tests using CTest.
- GitHub Actions CI for Ubuntu and Windows.
- Setup, usage, architecture, configuration, troubleshooting, and security documentation.

### Safety
- The built-in data is fictional and uses arbitrary simulation units. The software is not intended for diagnosis, treatment selection, or patient care.
