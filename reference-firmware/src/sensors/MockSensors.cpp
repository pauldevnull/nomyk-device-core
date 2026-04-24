#include "sensors/MockSensors.h"

namespace nomyk {

std::vector<Reading> MockEnvironmentSensor::sample() {
  return {
      Reading{SensorKind::SoilTemperature, Unit::Celsius, 21.8, Quality::Ok, std::nullopt, ""},
      Reading{SensorKind::AirTemperature, Unit::Celsius, 23.2, Quality::Ok, std::nullopt, ""},
      Reading{SensorKind::RelativeHumidity, Unit::Percent, 48.0, Quality::Ok, std::nullopt, ""},
  };
}

std::vector<Reading> MockLightSensor::sample() {
  return {
      Reading{SensorKind::AmbientLight, Unit::Lux, 840.0, Quality::Ok, std::nullopt, ""},
  };
}

}  // namespace nomyk
