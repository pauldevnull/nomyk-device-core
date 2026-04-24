# Device Hardware

This reference models a plant sensor as a compact edge device built around a microcontroller, environmental sensors, a moisture probe, local indication, and optional power-management hardware.

## Conceptual Block Diagram

```mermaid
flowchart TB
  MCU[Microcontroller] --> ADC[ADC input]
  MCU --> I2C[I2C bus]
  MCU --> GPIO[GPIO / LED driver]
  MCU --> Radio[Wi-Fi or BLE radio]
  ADC --> Moisture[Soil moisture probe]
  I2C --> Air[Air temperature / humidity]
  I2C --> Light[Ambient light]
  GPIO --> LED[Status LED]
  Power[Power input and regulation] --> MCU
  Power --> Sensors[Sensor rail]
```

## Sensor Classes

| Sensor | Example signal | Why it matters |
| --- | --- | --- |
| Soil moisture | Raw ADC or capacitance-derived value | Indicates water availability near roots. |
| Soil temperature | Digital temperature reading | Helps interpret plant conditions and sensor drift. |
| Air temperature | Digital temperature reading | Context for plant stress and indoor climate. |
| Relative humidity | Digital humidity reading | Context for transpiration and drying behavior. |
| Ambient light | Lux or relative light level | Indicates whether a plant is receiving enough light. |

The public reference avoids exact part numbers because parts change. The architecture treats each sensor as replaceable behind a stable adapter.

## Hardware Boundaries

Good embedded design keeps these boundaries explicit:

- **Analog conditioning** belongs near the probe and ADC.
- **Bus-specific code** belongs in adapters.
- **Calibration constants** belong in durable device configuration.
- **Plant interpretation** belongs above the hardware layer.
- **Cloud transport** should not know pin numbers or sensor register maps.

## Power Notes

Plant devices spend most of their time waiting. A production design may use deep sleep, low-power sensor rails, retained memory, and adaptive sample intervals. The public reference keeps the runtime simple but preserves the same architectural idea: sampling cadence is configuration, not hard-coded behavior.

## Reliability Considerations

- Handle missing or saturated sensor values explicitly.
- Include quality flags in telemetry.
- Preserve raw readings for debugging.
- Treat calibration as invalid until required anchors exist.
- Make LED fault states observable without a debugger.
