#include "status-light/StatusLight.h"

namespace nomyk {

PlantState classifyMoisture(double percent) {
  if (percent < 25.0) {
    return PlantState::Dry;
  }
  if (percent > 80.0) {
    return PlantState::Saturated;
  }
  return PlantState::Comfortable;
}

StatusFrame chooseStatus(const DeviceContext& context) {
  if (context.sensorFault) {
    return {"sensor_fault", "red", "repeating_blink", 100};
  }
  if (context.provisioning) {
    return {"provisioning", "blue", "breathe", 80};
  }
  if (!context.connected) {
    return {"connecting", "cyan", "short_pulse", 70};
  }
  if (context.quietHours) {
    return {"quiet", "off", "none", 60};
  }

  switch (context.plantState) {
    case PlantState::Dry:
      return {"dry", "amber", "gentle_pulse", 40};
    case PlantState::Saturated:
      return {"saturated", "blue", "still", 40};
    case PlantState::Comfortable:
      return {"healthy", "green", "slow_glow", 30};
    case PlantState::Unknown:
      return {"unknown", "white", "slow_pulse", 20};
  }

  return {"unknown", "white", "slow_pulse", 20};
}

}  // namespace nomyk
