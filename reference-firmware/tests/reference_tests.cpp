#include "sensors/Calibration.h"
#include "status-light/StatusLight.h"

#include <cmath>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void expect(bool condition, const std::string& name) {
  if (!condition) {
    std::cerr << "FAIL: " << name << "\n";
    ++failures;
  }
}

void testValidCalibrationNormalizesMoisture() {
  const nomyk::SoilMoistureCalibration profile{
      "soil-profile-v1",
      3100.0,
      1320.0,
      "dry",
      "wet",
      100.0,
  };

  const nomyk::Reading reading = nomyk::normalizeSoilMoisture(1870.0, profile);

  expect(reading.quality == nomyk::Quality::Ok, "valid calibration produces ok quality");
  expect(std::abs(reading.value - 69.1) < 0.1, "valid calibration maps raw ADC to percent");
  expect(reading.calibrationId == "soil-profile-v1", "calibration id is preserved");
}

void testInvalidCalibrationIsExplicit() {
  const nomyk::SoilMoistureCalibration profile{
      "bad-profile",
      2000.0,
      2050.0,
      "dry",
      "wet",
      100.0,
  };

  const nomyk::Reading reading = nomyk::normalizeSoilMoisture(2025.0, profile);

  expect(reading.quality == nomyk::Quality::Uncalibrated, "invalid calibration is uncalibrated");
  expect(reading.value == 0.0, "invalid calibration does not invent precision");
}

void testStatusLightPriority() {
  const nomyk::StatusFrame fault = nomyk::chooseStatus(nomyk::DeviceContext{
      false,
      true,
      true,
      true,
      nomyk::PlantState::Comfortable,
  });

  expect(fault.state == "sensor_fault", "sensor fault outranks quiet hours");

  const nomyk::StatusFrame dry = nomyk::chooseStatus(nomyk::DeviceContext{
      false,
      true,
      false,
      false,
      nomyk::PlantState::Dry,
  });

  expect(dry.state == "dry", "dry plant state selects dry status");
  expect(dry.color == "amber", "dry plant state uses amber color");
}

}  // namespace

int main() {
  testValidCalibrationNormalizesMoisture();
  testInvalidCalibrationIsExplicit();
  testStatusLightPriority();

  if (failures > 0) {
    std::cerr << failures << " test expectation(s) failed\n";
    return 1;
  }

  std::cout << "All reference tests passed\n";
  return 0;
}
