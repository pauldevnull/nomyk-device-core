#include "sensors/Calibration.h"
#include "sensors/MockSensors.h"
#include "status-light/StatusLight.h"
#include "telemetry/Telemetry.h"

#include <iostream>
#include <vector>

int main() {
  using namespace nomyk;

  const SoilMoistureCalibration soilCalibration{
      "soil-profile-v1",
      3100.0,
      1320.0,
      "dry",
      "wet",
      100.0,
  };

  const double rawSoilAdc = 1870.0;
  std::vector<Reading> readings;
  readings.push_back(normalizeSoilMoisture(rawSoilAdc, soilCalibration));

  MockEnvironmentSensor environment;
  MockLightSensor light;

  for (const Reading& reading : environment.sample()) {
    readings.push_back(reading);
  }
  for (const Reading& reading : light.sample()) {
    readings.push_back(reading);
  }

  const PlantState plantState = classifyMoisture(readings.front().value);
  const StatusFrame status = chooseStatus(DeviceContext{
      false,
      true,
      false,
      readings.front().quality == Quality::SensorFault,
      plantState,
  });

  const TelemetryEnvelope envelope{
      "1.0.0",
      "demo-device-001",
      "0.1.0-reference",
      "2026-04-24T07:30:00Z",
      42,
      readings,
      DeviceStatus{82, -58, 3600},
  };

  std::cout << "status=" << status.state << " color=" << status.color
            << " pattern=" << status.pattern << "\n";
  std::cout << toJson(envelope) << "\n";

  return 0;
}
