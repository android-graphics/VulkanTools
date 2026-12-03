/* Copyright (C) 2026 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "thermal_collector.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <system_error>
#include <unordered_set>
#include <utility>

namespace apa::thermal {
namespace {

std::string_view Trim(std::string_view sv) {
    while (!sv.empty() && (sv.front() == ' ' || sv.front() == '\t' || sv.front() == '\r' || sv.front() == '\n')) {
        sv.remove_prefix(1);
    }
    while (!sv.empty() && (sv.back() == ' ' || sv.back() == '\t' || sv.back() == '\r' || sv.back() == '\n')) {
        sv.remove_suffix(1);
    }
    return sv;
}

std::optional<double> ParseDouble(std::string_view sv) {
    sv = Trim(sv);
    if (sv.empty()) {
        return std::nullopt;
    }
    // strtod gives uniform scientific-notation support across host and NDK standard libraries.
    std::string buf(sv);
    char* end = nullptr;
    const double val = std::strtod(buf.c_str(), &end);
    if (end != buf.c_str() + buf.size() || !std::isfinite(val)) {
        return std::nullopt;
    }
    return val;
}

std::optional<ThermalZoneReading> ParseTemperatureLine(std::string_view line) {
    const size_t open = line.find("Temperature{");
    if (open == std::string_view::npos) {
        return std::nullopt;
    }
    const size_t close = line.find('}', open);
    if (close == std::string_view::npos) {
        return std::nullopt;
    }
    const std::string_view body = line.substr(open + std::string_view("Temperature{").size(),
                                              close - (open + std::string_view("Temperature{").size()));

    auto extract_field = [body](std::string_view key) -> std::optional<std::string_view> {
        size_t search_from = 0;
        while (true) {
            const size_t pos = body.find(key, search_from);
            if (pos == std::string_view::npos) {
                return std::nullopt;
            }
            if (pos == 0 || body[pos - 1] == ' ' || body[pos - 1] == '\t' || body[pos - 1] == ',') {
                const size_t start = pos + key.size();
                const size_t comma = body.find(',', start);
                const std::string_view raw =
                    comma == std::string_view::npos ? body.substr(start) : body.substr(start, comma - start);
                return Trim(raw);
            }
            search_from = pos + 1;
        }
    };

    const auto name = extract_field("mName=");
    const auto raw_value = extract_field("mValue=");
    if (!name.has_value() || name->empty() || !raw_value.has_value()) {
        return std::nullopt;
    }
    const auto parsed = ParseDouble(*raw_value);
    if (!parsed.has_value()) {
        return std::nullopt;
    }
    const auto sanitized = SanitizeTemperatureCelsius(*parsed);
    if (!sanitized.has_value()) {
        return std::nullopt;
    }
    return ThermalZoneReading{std::string(*name), *sanitized};
}

std::vector<ThermalZoneReading> ParseSection(std::string_view output, std::string_view header, bool* header_found) {
    *header_found = false;
    std::vector<ThermalZoneReading> readings;
    std::unordered_set<std::string> seen_names;
    bool in_section = false;

    size_t pos = 0;
    while (pos < output.size()) {
        const size_t nl = output.find('\n', pos);
        const std::string_view raw_line = nl == std::string_view::npos ? output.substr(pos) : output.substr(pos, nl - pos);
        pos = nl == std::string_view::npos ? output.size() : nl + 1;

        const std::string_view trimmed = Trim(raw_line);
        if (!in_section) {
            if (trimmed == header) {
                in_section = true;
                *header_found = true;
            }
            continue;
        }

        const bool indented = !raw_line.empty() && (raw_line.front() == ' ' || raw_line.front() == '\t');
        if (!indented) {
            break;
        }
        if (const auto reading = ParseTemperatureLine(trimmed); reading.has_value()) {
            if (seen_names.insert(reading->name).second) {
                readings.push_back(*reading);
            }
        }
    }
    return readings;
}

std::optional<std::string> ReadSmallTextFile(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return std::nullopt;
    }
    std::string line;
    if (!std::getline(in, line)) {
        return std::nullopt;
    }
    const std::string_view trimmed = Trim(line);
    if (trimmed.empty()) {
        return std::nullopt;
    }
    return std::string(trimmed);
}

}  // namespace

std::optional<double> SanitizeTemperatureCelsius(double value) {
    if (!std::isfinite(value) || value < ThermalConstants::kMinValidTemperatureCelsius ||
        value > ThermalConstants::kMaxValidTemperatureCelsius) {
        return std::nullopt;
    }
    return value;
}

std::vector<ThermalZoneReading> ParseDumpsysThermalServiceOutput(std::string_view output) {
    bool found_current = false;
    auto current = ParseSection(output, "Current temperatures from HAL:", &found_current);
    if (found_current) {
        return current;
    }
    bool found_cached = false;
    return ParseSection(output, "Cached temperatures:", &found_cached);
}

std::vector<ThermalZoneReading> ReadSysfsThermalZones(const char* thermal_root) {
    std::vector<ThermalZoneReading> readings;
    if (thermal_root == nullptr || thermal_root[0] == '\0') {
        return readings;
    }

    std::error_code ec;
    const std::filesystem::path root(thermal_root);
    if (!std::filesystem::exists(root, ec) || ec) {
        return readings;
    }

    constexpr std::string_view kZonePrefix = "thermal_zone";
    struct ZoneEntry {
        bool has_index = false;
        int index = 0;
        std::filesystem::path path;
    };
    std::vector<ZoneEntry> zone_dirs;
    for (const auto& entry : std::filesystem::directory_iterator(root, std::filesystem::directory_options::skip_permission_denied, ec)) {
        if (ec) {
            break;
        }
        if (!std::filesystem::is_directory(entry.path(), ec) || ec) {
            ec.clear();
            continue;
        }
        const std::string filename = entry.path().filename().string();
        if (filename.rfind(kZonePrefix, 0) != 0) {
            continue;
        }
        int index = 0;
        const char* begin = filename.data() + kZonePrefix.size();
        const char* end = filename.data() + filename.size();
        const auto [ptr, index_ec] = std::from_chars(begin, end, index);
        const bool has_index = (index_ec == std::errc() && ptr == end);
        zone_dirs.push_back(ZoneEntry{has_index, index, entry.path()});
    }
    std::sort(zone_dirs.begin(), zone_dirs.end(), [](const ZoneEntry& a, const ZoneEntry& b) {
        if (a.has_index != b.has_index) {
            return a.has_index;
        }
        if (a.has_index && a.index != b.index) {
            return a.index < b.index;
        }
        return a.path < b.path;
    });

    std::unordered_set<std::string> seen_names;
    for (const auto& dir : zone_dirs) {
        const auto name = ReadSmallTextFile(dir.path / "type");
        const auto raw_temp = ReadSmallTextFile(dir.path / "temp");
        if (!name.has_value() || !raw_temp.has_value()) {
            continue;
        }
        long long millidegrees = 0;
        const char* begin = raw_temp->data();
        const char* end = begin + raw_temp->size();
        const auto [ptr, parse_ec] = std::from_chars(begin, end, millidegrees);
        if (parse_ec != std::errc() || ptr != end) {
            continue;
        }
        const auto celsius = SanitizeTemperatureCelsius(static_cast<double>(millidegrees) / 1000.0);
        if (!celsius.has_value()) {
            continue;
        }
        if (seen_names.insert(*name).second) {
            readings.push_back(ThermalZoneReading{*name, *celsius});
        }
    }
    return readings;
}

ThermalCollector::ThermalCollector(ThermalSource& source, Emitter emitter, int forecast_seconds, ZoneEmitter zone_emitter)
    : source_(source),
      emitter_(std::move(emitter)),
      zone_emitter_(std::move(zone_emitter)),
      thresholds_(ReadThresholds(source)),
      forecast_seconds_(forecast_seconds),
      forecast_supported_(forecast_seconds > 0) {}

void ThermalCollector::Sample() {
    if (const std::optional<AThermalStatus> status = source_.CurrentThermalStatus(); status.has_value()) {
        emitter_(ThermalConstants::kStatusCounter, static_cast<double>(*status));
    }
    if (forecast_supported_ && (tick_++ % 2) == 1) {
        if (EmitHeadroom(ThermalConstants::kHeadroomForecastCounter, source_.ThermalHeadroom(forecast_seconds_))) {
            forecast_failures_ = 0;
        } else if (++forecast_failures_ >= kMaxForecastFailures) {
            forecast_supported_ = false;
        }
        return;
    }
    EmitHeadroom(ThermalConstants::kHeadroomCounter, source_.ThermalHeadroom(0));
}

void ThermalCollector::SampleZones() const {
    if (!zone_emitter_) {
        return;
    }
    const std::string_view prefix = ThermalConstants::kZoneCounterPrefix;
    std::string counter_name(prefix);
    for (const auto& zone : source_.ThermalZones()) {
        if (const auto sanitized = SanitizeTemperatureCelsius(zone.temperature_celsius); sanitized.has_value()) {
            counter_name.resize(prefix.size());
            counter_name.append(zone.name);
            zone_emitter_(counter_name, *sanitized);
        }
    }
}

void ThermalCollector::EmitThresholds() const {
    for (const auto& [name, value] : thresholds_) {
        EmitHeadroom(name, value);
    }
}

ThermalCollector::ThresholdList ThermalCollector::ReadThresholds(ThermalSource& source) {
    ThresholdList thresholds;
    for (const auto& [status, value] : source.ThermalHeadroomThresholds()) {
        const char* name = ThermalConstants::ThresholdCounterName(status);
        if (name != nullptr) {
            thresholds.emplace_back(name, value);
        }
    }
    return thresholds;
}

bool ThermalCollector::EmitHeadroom(const char* counter, std::optional<float> headroom) const {
    if (!headroom.has_value() || !std::isfinite(*headroom) || *headroom < 0.0f) {
        return false;
    }
    emitter_(counter, *headroom);
    return true;
}

}  // namespace apa::thermal
