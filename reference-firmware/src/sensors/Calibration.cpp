#include "sensors/Calibration.h"

#include <algorithm>
#include <cmath>

namespace nomyk {
namespace {

double clampPercent(double value) {
  return std::max(0.0, std::min(100.0, value));
}

}  // namespace

bool isValid(const SoilMoistureCalibration& profile) {
  const bool labelsDescribeAnchors =
      (profile.lowLabel == "dry" || profile.lowLabel == "wet") &&
      (profile.highLabel == "dry" || profile.highLabel == "wet") &&
      profile.lowLabel != profile.highLabel;

  return !profile.calibrationId.empty() && labelsDescribeAnchors &&
         std::abs(profile.rawHigh - profile.rawLow) >= profile.minimumSpan;
}

Reading normalizeSoilMoisture(double rawAdc, const SoilMoistureCalibration& profile) {
  Reading reading{
      SensorKind::SoilMoisture,
      Unit::Percent,
      0.0,
      Quality::Uncalibrated,
      RawValue{"adc", rawAdc},
      profile.calibrationId,
  };

  if (!isValid(profile)) {
    return reading;
  }

  const double dryRaw = profile.lowLabel == "dry" ? profile.rawLow : profile.rawHigh;
  const double wetRaw = profile.lowLabel == "wet" ? profile.rawLow : profile.rawHigh;
  const double span = wetRaw - dryRaw;
  const double normalized = ((rawAdc - dryRaw) / span) * 100.0;

  reading.value = clampPercent(normalized);
  reading.quality = normalized < -5.0 || normalized > 105.0 ? Quality::OutOfRange : Quality::Ok;
  return reading;
}

const char* toString(SensorKind kind) {
  switch (kind) {
    case SensorKind::SoilMoisture:
      return "soil_moisture";
    case SensorKind::SoilTemperature:
      return "soil_temperature";
    case SensorKind::AirTemperature:
      return "air_temperature";
    case SensorKind::RelativeHumidity:
      return "relative_humidity";
    case SensorKind::AmbientLight:
      return "ambient_light";
  }
  return "unknown";
}

const char* toString(Unit unit) {
  switch (unit) {
    case Unit::Percent:
      return "percent";
    case Unit::Celsius:
      return "celsius";
    case Unit::Lux:
      return "lux";
    case Unit::RawAdc:
      return "raw_adc";
  }
  return "unknown";
}

const char* toString(Quality quality) {
  switch (quality) {
    case Quality::Ok:
      return "ok";
    case Quality::Estimated:
      return "estimated";
    case Quality::Uncalibrated:
      return "uncalibrated";
    case Quality::OutOfRange:
      return "out_of_range";
    case Quality::SensorFault:
      return "sensor_fault";
  }
  return "sensor_fault";
}

}  // namespace nomyk
