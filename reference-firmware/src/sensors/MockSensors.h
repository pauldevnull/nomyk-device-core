#pragma once

#include "sensors/Sensor.h"

namespace nomyk {

class MockEnvironmentSensor final : public Sensor {
 public:
  std::vector<Reading> sample() override;
};

class MockLightSensor final : public Sensor {
 public:
  std::vector<Reading> sample() override;
};

}  // namespace nomyk
