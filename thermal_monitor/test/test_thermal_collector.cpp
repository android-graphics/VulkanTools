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

#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace apa::thermal {
namespace {

using CounterSample = std::pair<std::string, double>;

class FakeThermalSource final : public ThermalSource {
   public:
    FakeThermalSource(std::optional<AThermalStatus> status, std::optional<float> headroom,
                      std::optional<float> forecast = std::nullopt, std::map<AThermalStatus, float> thresholds = {},
                      std::vector<ThermalZoneReading> zones = {})
        : status_(status), headroom_(headroom), forecast_(forecast), thresholds_(std::move(thresholds)), zones_(std::move(zones)) {}

    std::optional<AThermalStatus> CurrentThermalStatus() override { return status_; }

    std::optional<float> ThermalHeadroom(int forecast_seconds) override {
        headroom_queries_.push_back(forecast_seconds);
        return forecast_seconds == 0 ? headroom_ : forecast_;
    }

    std::map<AThermalStatus, float> ThermalHeadroomThresholds() override {
        ++thresholds_read_count_;
        return thresholds_;
    }

    std::vector<ThermalZoneReading> ThermalZones() override { return zones_; }

    int ThresholdsReadCount() const { return thresholds_read_count_; }

    const std::vector<int>& HeadroomQueries() const { return headroom_queries_; }

   private:
    std::optional<AThermalStatus> status_;
    std::optional<float> headroom_;
    std::optional<float> forecast_;
    std::map<AThermalStatus, float> thresholds_;
    std::vector<ThermalZoneReading> zones_;
    int thresholds_read_count_ = 0;
    std::vector<int> headroom_queries_;
};

// Tests for ThermalCollector's sampling policy, which is the part that has to cope with what real
// devices actually report.
class ThermalCollectorTest : public ::testing::Test {
   protected:
    std::vector<CounterSample> emitted_;
    ThermalCollector::Emitter emitter_ = [this](const char* name, double value) { emitted_.emplace_back(name, value); };
};

TEST_F(ThermalCollectorTest, InterleavesCurrentAndForecastHeadroomOnAlternatingTicks) {
    FakeThermalSource source(/*status=*/ATHERMAL_STATUS_MODERATE, /*headroom=*/0.93f, /*forecast=*/1.04f);
    ThermalCollector collector(source, emitter_, /*forecast_seconds=*/10);

    collector.Sample();
    collector.Sample();
    collector.Sample();

    EXPECT_EQ(source.HeadroomQueries(), (std::vector<int>{0, 10, 0}));
    const std::vector<CounterSample> expected = {
        {ThermalConstants::kStatusCounter, 2}, {ThermalConstants::kHeadroomCounter, 0.93f},
        {ThermalConstants::kStatusCounter, 2}, {ThermalConstants::kHeadroomForecastCounter, 1.04f},
        {ThermalConstants::kStatusCounter, 2}, {ThermalConstants::kHeadroomCounter, 0.93f},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, DisablesForecastWhenHorizonIsZero) {
    FakeThermalSource source(/*status=*/ATHERMAL_STATUS_LIGHT, /*headroom=*/0.8f, /*forecast=*/0.9f);
    ThermalCollector collector(source, emitter_, /*forecast_seconds=*/0);

    collector.Sample();
    collector.Sample();

    EXPECT_EQ(source.HeadroomQueries(), (std::vector<int>{0, 0}));
    const std::vector<CounterSample> expected = {
        {ThermalConstants::kStatusCounter, 1},
        {ThermalConstants::kHeadroomCounter, 0.8f},
        {ThermalConstants::kStatusCounter, 1},
        {ThermalConstants::kHeadroomCounter, 0.8f},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, SkipsFailedForecastTickWithoutRetryingCurrentHeadroom) {
    FakeThermalSource source(/*status=*/ATHERMAL_STATUS_LIGHT, /*headroom=*/0.8f, /*forecast=*/std::nullopt);
    ThermalCollector collector(source, emitter_, /*forecast_seconds=*/10);

    collector.Sample();
    collector.Sample();

    // Retrying the current headroom on the failed forecast tick would hit the ~1 Hz rate limit.
    EXPECT_EQ(source.HeadroomQueries(), (std::vector<int>{0, 10}));
    const std::vector<CounterSample> expected = {
        {ThermalConstants::kStatusCounter, 1},
        {ThermalConstants::kHeadroomCounter, 0.8f},
        {ThermalConstants::kStatusCounter, 1},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, DropsForecastOnlyAfterRepeatedFailures) {
    FakeThermalSource source(/*status=*/std::nullopt, /*headroom=*/0.8f, /*forecast=*/std::nullopt);
    ThermalCollector collector(source, emitter_, /*forecast_seconds=*/10);

    for (int i = 0; i < 9; ++i) {
        collector.Sample();
    }

    // Three failed forecast ticks (1, 3, 5) disable the forecast; after that every tick is current.
    EXPECT_EQ(source.HeadroomQueries(), (std::vector<int>{0, 10, 0, 10, 0, 10, 0, 0, 0}));
}

TEST_F(ThermalCollectorTest, KeepsForecastAfterTransientFailures) {
    // Each fake failure is followed by a success, so the failure count never reaches the limit.
    class FlakyForecastSource final : public ThermalSource {
       public:
        std::optional<AThermalStatus> CurrentThermalStatus() override { return std::nullopt; }
        std::optional<float> ThermalHeadroom(int forecast_seconds) override {
            if (forecast_seconds == 0) {
                return 0.8f;
            }
            return (forecast_calls_++ % 2) == 0 ? std::nullopt : std::optional<float>(0.9f);
        }
        std::map<AThermalStatus, float> ThermalHeadroomThresholds() override { return {}; }

       private:
        int forecast_calls_ = 0;
    } source;
    ThermalCollector collector(source, emitter_, /*forecast_seconds=*/10);

    for (int i = 0; i < 12; ++i) {
        collector.Sample();
    }

    const std::vector<CounterSample> expected = {
        {ThermalConstants::kHeadroomCounter, 0.8f},         {ThermalConstants::kHeadroomCounter, 0.8f},
        {ThermalConstants::kHeadroomForecastCounter, 0.9f}, {ThermalConstants::kHeadroomCounter, 0.8f},
        {ThermalConstants::kHeadroomCounter, 0.8f},         {ThermalConstants::kHeadroomForecastCounter, 0.9f},
        {ThermalConstants::kHeadroomCounter, 0.8f},         {ThermalConstants::kHeadroomCounter, 0.8f},
        {ThermalConstants::kHeadroomForecastCounter, 0.9f},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, EmitsHeadroomWithoutRounding) {
    // The Galaxy S25 puts LIGHT at 0.867 and MODERATE at 0.933, so any rounding has to keep at
    // least three decimal places. Perfetto counters are doubles, so there is none.
    FakeThermalSource source(/*status=*/ATHERMAL_STATUS_NONE, /*headroom=*/0.8674f);
    ThermalCollector(source, emitter_).Sample();

    ASSERT_EQ(emitted_.size(), 2u);
    EXPECT_EQ(emitted_[1], CounterSample(ThermalConstants::kHeadroomCounter, 0.8674f));
}

TEST_F(ThermalCollectorTest, OmitsHeadroomEntirelyOnDeviceThatDoesNotReportIt) {
    FakeThermalSource source(
        /*status=*/ATHERMAL_STATUS_LIGHT,
        /*headroom=*/std::nullopt,
        /*forecast=*/std::nullopt,
        /*thresholds=*/{{ATHERMAL_STATUS_LIGHT, 0.7f}});
    ThermalCollector collector(source, emitter_);

    collector.Sample();

    // A status track and no headroom track, rather than a headroom track full of a sentinel the
    // host would have to strip.
    const std::vector<CounterSample> expected = {
        {ThermalConstants::kStatusCounter, 1},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, IgnoresNonFiniteOrNegativeHeadroom) {
    FakeThermalSource nan_source(
        /*status=*/ATHERMAL_STATUS_LIGHT,
        /*headroom=*/std::numeric_limits<float>::quiet_NaN(),
        /*forecast=*/std::nullopt,
        /*thresholds=*/{{ATHERMAL_STATUS_LIGHT, 0.7f}});
    ThermalCollector(nan_source, emitter_).Sample();

    FakeThermalSource negative_source(
        /*status=*/ATHERMAL_STATUS_LIGHT,
        /*headroom=*/-1.0f,
        /*forecast=*/-1.0f,
        /*thresholds=*/{{ATHERMAL_STATUS_LIGHT, 0.7f}});
    ThermalCollector negative_collector(negative_source, emitter_, /*forecast_seconds=*/10);
    negative_collector.Sample();
    negative_collector.Sample();

    // A rejected forecast tick emits no headroom rather than retrying the current headroom.
    EXPECT_EQ(negative_source.HeadroomQueries(), (std::vector<int>{0, 10}));
    const std::vector<CounterSample> expected = {
        {ThermalConstants::kStatusCounter, 1},
        {ThermalConstants::kStatusCounter, 1},
        {ThermalConstants::kStatusCounter, 1},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, OmitsStatusOnDeviceThatDoesNotReportIt) {
    FakeThermalSource source(/*status=*/std::nullopt, /*headroom=*/0.5f);
    ThermalCollector collector(source, emitter_);

    collector.Sample();

    const std::vector<CounterSample> expected = {
        {ThermalConstants::kHeadroomCounter, 0.5},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, SamplesDoNotIncludeThresholds) {
    FakeThermalSource source(
        /*status=*/ATHERMAL_STATUS_NONE,
        /*headroom=*/0.8f,
        /*forecast=*/std::nullopt,
        /*thresholds=*/{{ATHERMAL_STATUS_LIGHT, 0.867f}});
    ThermalCollector collector(source, emitter_, /*forecast_seconds=*/0);

    collector.Sample();

    const std::vector<CounterSample> expected = {
        {ThermalConstants::kStatusCounter, 0},
        {ThermalConstants::kHeadroomCounter, 0.8f},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, ReadsThresholdsOnceAndEmitsTheValidOnes) {
    // The Galaxy S25 reports SEVERE as NaN even though LIGHT and MODERATE are populated.
    FakeThermalSource source(
        /*status=*/ATHERMAL_STATUS_NONE,
        /*headroom=*/0.8f,
        /*forecast=*/0.9f,
        /*thresholds=*/
        {
            {ATHERMAL_STATUS_NONE, 0.0f},
            {ATHERMAL_STATUS_LIGHT, 0.867f},
            {ATHERMAL_STATUS_MODERATE, 0.933f},
            {ATHERMAL_STATUS_SEVERE, std::numeric_limits<float>::quiet_NaN()},
        });
    ThermalCollector collector(source, emitter_, /*forecast_seconds=*/10);

    // Once per tracing session.
    collector.EmitThresholds();
    collector.EmitThresholds();

    EXPECT_EQ(source.ThresholdsReadCount(), 1);
    const std::vector<CounterSample> expected = {
        {"sherlock.thermal.headroom.threshold.light", 0.867f},
        {"sherlock.thermal.headroom.threshold.moderate", 0.933f},
        {"sherlock.thermal.headroom.threshold.light", 0.867f},
        {"sherlock.thermal.headroom.threshold.moderate", 0.933f},
    };
    EXPECT_EQ(emitted_, expected);
}

TEST_F(ThermalCollectorTest, SanitizeTemperatureRejectsSentinelsAndNonFinite) {
    EXPECT_EQ(SanitizeTemperatureCelsius(38.5), std::optional<double>(38.5));
    EXPECT_EQ(SanitizeTemperatureCelsius(0.0), std::optional<double>(0.0));
    EXPECT_EQ(SanitizeTemperatureCelsius(-3.4028235e38), std::nullopt);
    EXPECT_EQ(SanitizeTemperatureCelsius(-2888.0), std::nullopt);
    EXPECT_EQ(SanitizeTemperatureCelsius(-274.0), std::nullopt);
    EXPECT_EQ(SanitizeTemperatureCelsius(1500.0), std::nullopt);
    EXPECT_EQ(SanitizeTemperatureCelsius(std::numeric_limits<double>::quiet_NaN()), std::nullopt);
    EXPECT_EQ(SanitizeTemperatureCelsius(std::numeric_limits<double>::infinity()), std::nullopt);
}

TEST_F(ThermalCollectorTest, ParsesLiveHalTemperaturesAndIgnoresStaleCacheAndSentinels) {
    const std::string dumpsys_output = R"(IsStatusOverride: false
Thermal Status: 0
Cached temperatures:
	Temperature{mValue=79.0, mType=0, mName=LITTLE, mStatus=0}
	Temperature{mValue=82.00001, mType=0, mName=BIG, mStatus=0}
HAL Ready: true
HAL connection:
	ThermalHAL AIDL 3  connected: yes
Current temperatures from HAL:
	Temperature{mValue=29.000002, mType=0, mName=LITTLE, mStatus=0}
	Temperature{mValue=-3.4028235E38, mType=1, mName=GPU, mStatus=0}
	Temperature{mValue=-2888.0, mType=-1, mName=USB-MINUS-CHARGING, mStatus=0}
	Temperature{mValue=24.281633, mType=3, mName=VIRTUAL-SKIN, mStatus=0}
	Temperature{mValue=29.000002, mType=0, mName=LITTLE, mStatus=0}
	Temperature{mOther_mName=WRONG, mName=SKIN-BOUNDARY, mValue=33.5, mStatus=0}
Current cooling devices from HAL:
	CoolingDevice{mValue=0, mType=0, mName=cpufreq, mStatus=0}
)";

    const std::vector<ThermalZoneReading> expected = {
        {"LITTLE", 29.000002},
        {"VIRTUAL-SKIN", 24.281633},
        {"SKIN-BOUNDARY", 33.5},
    };
    EXPECT_EQ(ParseDumpsysThermalServiceOutput(dumpsys_output), expected);
}

TEST_F(ThermalCollectorTest, FallsBackToCachedTemperaturesOnlyWhenHalSectionIsAbsent) {
    const std::string dumpsys_output = R"(Thermal Status: 0
Cached temperatures:
	Temperature{mValue=36.5, mType=3, mName=skin, mStatus=0}
HAL Ready: false
)";
    EXPECT_EQ(ParseDumpsysThermalServiceOutput(dumpsys_output), (std::vector<ThermalZoneReading>{{"skin", 36.5}}));

    const std::string empty_hal_section = R"(Cached temperatures:
	Temperature{mValue=79.0, mType=0, mName=LITTLE, mStatus=0}
Current temperatures from HAL:
HAL Ready: true
)";
    EXPECT_TRUE(ParseDumpsysThermalServiceOutput(empty_hal_section).empty());
}

namespace {
struct ScopedTempDir {
    std::filesystem::path path;
    explicit ScopedTempDir(std::string_view prefix)
        : path(std::filesystem::temp_directory_path() /
               (std::string(prefix) + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()))) {
        std::filesystem::create_directories(path);
    }
    ~ScopedTempDir() {
        std::error_code ec;
        std::filesystem::remove_all(path, ec);
    }
};
}  // namespace

TEST_F(ThermalCollectorTest, ReadsSysfsThermalZonesAndSkipsSentinels) {
    ScopedTempDir temp_dir("thermal_sysfs_test_");
    std::filesystem::create_directories(temp_dir.path / "thermal_zone0");
    std::filesystem::create_directories(temp_dir.path / "thermal_zone1");
    std::filesystem::create_directories(temp_dir.path / "thermal_zone2");
    std::filesystem::create_directories(temp_dir.path / "thermal_zone10");

    auto write_file = [](const std::filesystem::path& path, std::string_view content) {
        std::ofstream out(path);
        out << content;
    };
    write_file(temp_dir.path / "thermal_zone0" / "type", "BIG\n");
    write_file(temp_dir.path / "thermal_zone0" / "temp", "45123\n");
    write_file(temp_dir.path / "thermal_zone1" / "type", "GPU\n");
    write_file(temp_dir.path / "thermal_zone1" / "temp", "-274000\n");
    write_file(temp_dir.path / "thermal_zone2" / "type", "skin\n");
    write_file(temp_dir.path / "thermal_zone2" / "temp", "31000\n");
    // thermal_zone10 shares type "skin" and should lose to thermal_zone2 under numeric sorting.
    write_file(temp_dir.path / "thermal_zone10" / "type", "skin\n");
    write_file(temp_dir.path / "thermal_zone10" / "temp", "99000\n");
    // Regular file named thermal_zone99 should be skipped safely.
    write_file(temp_dir.path / "thermal_zone99", "not_a_dir\n");

    const auto zones = ReadSysfsThermalZones(temp_dir.path.string().c_str());

    EXPECT_EQ(zones, (std::vector<ThermalZoneReading>{{"BIG", 45.123}, {"skin", 31.0}}));
    EXPECT_TRUE(ReadSysfsThermalZones((temp_dir.path / "does_not_exist").string().c_str()).empty());
}

TEST_F(ThermalCollectorTest, SampleZonesEmitsPrefixedValidCounters) {
    FakeThermalSource source(
        /*status=*/ATHERMAL_STATUS_NONE,
        /*headroom=*/0.5f,
        /*forecast=*/std::nullopt,
        /*thresholds=*/{},
        /*zones=*/{{"LITTLE", 31.25}, {"GPU", -3.4028235e38}, {"VIRTUAL-SKIN", 28.5}});

    std::vector<CounterSample> zone_emitted;
    ThermalCollector collector(source, emitter_, 0, [&zone_emitted](std::string_view name, double value) {
        zone_emitted.emplace_back(std::string(name), value);
    });

    collector.SampleZones();

    const std::vector<CounterSample> expected = {
        {"sherlock.thermal.zone.LITTLE", 31.25},
        {"sherlock.thermal.zone.VIRTUAL-SKIN", 28.5},
    };
    EXPECT_EQ(zone_emitted, expected);
}

TEST_F(ThermalCollectorTest, SampleZonesWithEmptyZonesEmitsNothing) {
    FakeThermalSource source(
        /*status=*/ATHERMAL_STATUS_NONE,
        /*headroom=*/0.5f,
        /*forecast=*/std::nullopt,
        /*thresholds=*/{},
        /*zones=*/{});

    std::vector<CounterSample> zone_emitted;
    ThermalCollector collector(source, emitter_, 0, [&zone_emitted](std::string_view name, double value) {
        zone_emitted.emplace_back(std::string(name), value);
    });

    collector.SampleZones();
    EXPECT_TRUE(zone_emitted.empty());
}

}  // namespace
}  // namespace apa::thermal
