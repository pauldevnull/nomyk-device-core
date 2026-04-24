#include "sensors/Calibration.h"
#include "status-light/StatusLight.h"
#include "telemetry/Telemetry.h"

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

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

void testTelemetrySerializationIncludesPublicContractFields() {
  const nomyk::TelemetryEnvelope envelope{
      "1.0.0",
      "demo-device-001",
      "0.1.0-reference",
      "2026-04-24T07:30:00Z",
      7,
      std::vector<nomyk::Reading>{
          nomyk::Reading{
              nomyk::SensorKind::SoilMoisture,
              nomyk::Unit::Percent,
              69.1,
              nomyk::Quality::Ok,
              nomyk::RawValue{"adc", 1870.0},
              "soil-profile-v1",
          },
          nomyk::Reading{
              nomyk::SensorKind::AmbientLight,
              nomyk::Unit::Lux,
              840.0,
              nomyk::Quality::Ok,
              std::nullopt,
              "",
          },
      },
      nomyk::DeviceStatus{82, -58, 3600},
  };

  const std::string json = nomyk::toJson(envelope);

  expect(json.find("\"schema_version\":\"1.0.0\"") != std::string::npos,
         "telemetry JSON includes schema version");
  expect(json.find("\"device_id\":\"demo-device-001\"") != std::string::npos,
         "telemetry JSON includes synthetic device id");
  expect(json.find("\"sequence\":7") != std::string::npos, "telemetry JSON includes sequence");
  expect(json.find("\"kind\":\"soil_moisture\"") != std::string::npos,
         "telemetry JSON includes soil moisture reading");
  expect(json.find("\"raw\":{\"kind\":\"adc\",\"value\":1870.00}") != std::string::npos,
         "telemetry JSON includes raw ADC value");
  expect(json.find("\"device_status\"") != std::string::npos,
         "telemetry JSON includes device status block");
  expect(json.find("\"uptime_seconds\":3600") != std::string::npos,
         "telemetry JSON includes uptime");
}

void testTelemetrySerializationEscapesStrings() {
  const nomyk::TelemetryEnvelope envelope{
      "1.0.0",
      "demo-device-quote\"test",
      "0.1.0-reference",
      "2026-04-24T07:30:00Z",
      8,
      std::vector<nomyk::Reading>{
          nomyk::Reading{
              nomyk::SensorKind::SoilMoisture,
              nomyk::Unit::Percent,
              50.0,
              nomyk::Quality::Ok,
              std::nullopt,
              "profile\\demo",
          },
      },
      nomyk::DeviceStatus{50, -60, 120},
  };

  const std::string json = nomyk::toJson(envelope);

  expect(json.find("demo-device-quote\\\"test") != std::string::npos,
         "telemetry JSON escapes quotes");
  expect(json.find("profile\\\\demo") != std::string::npos,
         "telemetry JSON escapes backslashes");
}

}  // namespace

int main() {
  testValidCalibrationNormalizesMoisture();
  testInvalidCalibrationIsExplicit();
  testStatusLightPriority();
  testTelemetrySerializationIncludesPublicContractFields();
  testTelemetrySerializationEscapesStrings();

  if (failures > 0) {
    std::cerr << failures << " test expectation(s) failed\n";
    return 1;
  }

  std::cout << "All reference tests passed\n";
  return 0;
}
