# Reference Firmware

This directory contains a small, dependency-free C++ reference implementation of the Nomyk device loop.

It is not production firmware. It avoids private endpoints, credentials, provisioning code, real hardware pin maps, and commercial logic. The goal is to make the architecture easy to inspect:

- sensor interfaces return typed readings
- calibration maps raw soil values to normalized moisture
- telemetry builds a versioned JSON envelope
- the status-light controller chooses local device feedback

## Build

If you have CMake and a C++17 compiler:

```sh
cmake -S . -B build
cmake --build build
./build/nomyk-reference-firmware
ctest --test-dir build
```

On Windows PowerShell, the executable may be:

```powershell
.\build\Debug\nomyk-reference-firmware.exe
ctest --test-dir build -C Debug
```

## Porting Notes

To adapt this reference to real hardware:

1. Replace `MockSensors` with ADC, I2C, or one-wire adapters.
2. Replace the `std::cout` publisher with MQTT, HTTPS, BLE, or local storage.
3. Persist calibration profiles in non-volatile storage.
4. Drive a real LED or LED driver from the selected status frame.
5. Keep telemetry and config schemas versioned.

## Tests

The `tests/` directory contains a tiny framework-free test runner for calibration and status-light behavior. It is intentionally plain C++ so the reference remains portable.
