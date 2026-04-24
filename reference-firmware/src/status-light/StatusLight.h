#pragma once

#include <string>

namespace nomyk {

enum class PlantState {
  Unknown,
  Dry,
  Comfortable,
  Saturated
};

struct DeviceContext {
  bool provisioning = false;
  bool connected = false;
  bool quietHours = false;
  bool sensorFault = false;
  PlantState plantState = PlantState::Unknown;
};

struct StatusFrame {
  std::string state;
  std::string color;
  std::string pattern;
  int priority;
};

StatusFrame chooseStatus(const DeviceContext& context);
PlantState classifyMoisture(double percent);

}  // namespace nomyk
