#pragma once

#include <optional>
#include <string>

namespace nomyk {

enum class SensorKind {
  SoilMoisture,
  SoilTemperature,
  AirTemperature,
  RelativeHumidity,
  AmbientLight
};

enum class Unit {
  Percent,
  Celsius,
  Lux,
  RawAdc
};

enum class Quality {
  Ok,
  Estimated,
  Uncalibrated,
  OutOfRange,
  SensorFault
};

struct RawValue {
  std::string kind;
  double value;
};

struct Reading {
  SensorKind kind;
  Unit unit;
  double value;
  Quality quality;
  std::optional<RawValue> raw;
  std::string calibrationId;
};

const char* toString(SensorKind kind);
const char* toString(Unit unit);
const char* toString(Quality quality);

}  // namespace nomyk
