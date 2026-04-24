#pragma once

#include "sensors/SensorTypes.h"

#include <string>

namespace nomyk {

struct SoilMoistureCalibration {
  std::string calibrationId;
  double rawLow;
  double rawHigh;
  std::string lowLabel;
  std::string highLabel;
  double minimumSpan = 100.0;
};

bool isValid(const SoilMoistureCalibration& profile);
Reading normalizeSoilMoisture(double rawAdc, const SoilMoistureCalibration& profile);

}  // namespace nomyk
