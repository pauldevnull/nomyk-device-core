#pragma once

#include "sensors/SensorTypes.h"

#include <vector>

namespace nomyk {

class Sensor {
 public:
  virtual ~Sensor() = default;
  virtual std::vector<Reading> sample() = 0;
};

}  // namespace nomyk
