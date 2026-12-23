#include "pulse/simulator.hpp"

#include <charconv>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace pulse {
namespace {

constexpr std::size_t kMaximumFileBytes = 64U * 1024U;
constexpr std::size_t kMaximumLineBytes = 1024U;

struct SourceLine {
    std::size_t number;
    std::string value;
};

std::string trim(std::string value) {
    const std::size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const std::size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1U);
}

std::vector<std::string> split_csv_row(const SourceLine& line) {
    if (line.value.find('"') != std::string::npos) {
        throw std::invalid_argument("scenario CSV line " + std::to_string(line.number) +
                                    ": quoted fields are not supported.");
    }
    std::vector<std::string> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index <= line.value.size(); ++index) {
        if (index == line.value.size() || line.value[index] == ',') {
            fields.push_back(trim(line.value.substr(start, index - start)));
            start = index + 1U;
        }
    }
    return fields;
}

void require_header(const SourceLine& line, const std::string& expected, const std::string& description) {
    if (line.value != expected) {
        throw std::invalid_argument("scenario CSV line " + std::to_string(line.number) +
                                    ": expected " + description + " header.");
    }
}

double parse_number(const std::string& text, const SourceLine& line, const std::string& field) {
    if (text.empty()) {
        throw std::invalid_argument("scenario CSV line " + std::to_string(line.number) +
                                    ": " + field + " must not be empty.");
    }
    double value = 0.0;
    const char* const begin = text.data();
    const char* const end = begin + text.size();
    const auto parsed = std::from_chars(begin, end, value, std::chars_format::general);
    if (parsed.ec != std::errc{} || parsed.ptr != end || !std::isfinite(value)) {
        throw std::invalid_argument("scenario CSV line " + std::to_string(line.number) +
                                    ": " + field + " must be a finite number.");
    }
    return value;
}

void append_source_line(
    std::string line,
    const std::size_t line_number,
    std::vector<SourceLine>& lines) {
    if (line_number == 1U && line.rfind("\xEF\xBB\xBF", 0U) == 0U) {
        line.erase(0U, 3U);
    }
    std::string cleaned = trim(std::move(line));
    if (cleaned.empty() || cleaned.front() == '#') return;
    lines.push_back(SourceLine{line_number, std::move(cleaned)});
    if (lines.size() > kMaxStrategies + 3U) {
        throw std::invalid_argument("scenario CSV contains more than 12 options.");
    }
}

}  // namespace

Scenario load_scenario_csv(const std::string& path) {
    if (path.empty()) throw std::invalid_argument("scenario file path must not be empty.");
    std::ifstream input(path);
    if (!input.is_open()) throw std::invalid_argument("cannot open scenario file: " + path);

    std::vector<SourceLine> lines;
    std::string line;
    std::size_t line_number = 1U;
    std::size_t total_bytes = 0U;
    char character = '\0';

    // Enforce limits before an untrusted line can cause an unbounded allocation.
    // The accepted file is at most 64 KiB and each working line is at most 1 KiB.
    while (input.get(character)) {
        ++total_bytes;
        if (total_bytes > kMaximumFileBytes) {
            throw std::invalid_argument("scenario CSV exceeds the 64 KiB file-size limit.");
        }
        if (character == '\n') {
            append_source_line(std::move(line), line_number, lines);
            line.clear();
            ++line_number;
            continue;
        }
        if (line.size() >= kMaximumLineBytes) {
            throw std::invalid_argument("scenario CSV line " + std::to_string(line_number) +
                                        " exceeds the 1024-byte line-size limit.");
        }
        line.push_back(character);
    }
    if (input.bad()) throw std::invalid_argument("failed while reading scenario file: " + path);
    if (!line.empty()) {
        append_source_line(std::move(line), line_number, lines);
    }
    if (lines.size() < 4U) {
        throw std::invalid_argument("scenario CSV must contain two headers, one scenario row, and at least one option row.");
    }

    require_header(lines[0], "scenario_id,baseline_index", "scenario");
    const std::vector<std::string> scenario_fields = split_csv_row(lines[1]);
    if (scenario_fields.size() != 2U) {
        throw std::invalid_argument("scenario CSV line " + std::to_string(lines[1].number) +
                                    ": scenario row must contain exactly 2 fields.");
    }
    require_header(lines[2], "option_id,expected_delta,variability,resource_units", "option");

    Scenario scenario;
    scenario.id = scenario_fields[0];
    scenario.baseline_index = parse_number(scenario_fields[1], lines[1], "baseline_index");
    scenario.strategies.reserve(lines.size() - 3U);
    for (std::size_t index = 3U; index < lines.size(); ++index) {
        const std::vector<std::string> fields = split_csv_row(lines[index]);
        if (fields.size() != 4U) {
            throw std::invalid_argument("scenario CSV line " + std::to_string(lines[index].number) +
                                        ": option row must contain exactly 4 fields.");
        }
        scenario.strategies.push_back(Strategy{
            fields[0],
            parse_number(fields[1], lines[index], "expected_delta"),
            parse_number(fields[2], lines[index], "variability"),
            parse_number(fields[3], lines[index], "resource_units")});
    }
    validate_scenario(scenario);
    return scenario;
}

}  // namespace pulse
