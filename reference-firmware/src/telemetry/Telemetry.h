#pragma once

#include "sensors/SensorTypes.h"

#include <string>
#include <vector>

namespace nomyk {

struct DeviceStatus {
  int batteryPercent;
  int networkRssiDbm;
  unsigned long uptimeSeconds;
};

struct TelemetryEnvelope {
  std::string schemaVersion;
  std::string deviceId;
  std::string firmwareVersion;
  std::string recordedAt;
  unsigned long sequence;
  std::vector<Reading> readings;
  DeviceStatus status;
};

std::string toJson(const TelemetryEnvelope& envelope);

}  // namespace nomyk
