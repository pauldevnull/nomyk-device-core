cmake_minimum_required(VERSION 3.16)

project(nomyk_reference_firmware LANGUAGES CXX)

add_executable(nomyk-reference-firmware
  src/main.cpp
  src/sensors/Calibration.cpp
  src/sensors/MockSensors.cpp
  src/status-light/StatusLight.cpp
  src/telemetry/Telemetry.cpp
)

target_compile_features(nomyk-reference-firmware PRIVATE cxx_std_17)
target_include_directories(nomyk-reference-firmware PRIVATE src)

enable_testing()

add_executable(nomyk-reference-tests
  tests/reference_tests.cpp
  src/sensors/Calibration.cpp
  src/status-light/StatusLight.cpp
  src/telemetry/Telemetry.cpp
)

target_compile_features(nomyk-reference-tests PRIVATE cxx_std_17)
target_include_directories(nomyk-reference-tests PRIVATE src)

add_test(NAME nomyk-reference-tests COMMAND nomyk-reference-tests)
