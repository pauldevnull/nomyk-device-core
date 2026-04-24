# Calibration

Calibration turns raw sensor signals into values that can be compared across devices, probes, and environments.

For plant sensing, calibration is not a one-time math trick. It is a lifecycle:

1. **Factory or default profile** gives the device safe initial behavior.
2. **Dry anchor** records the sensor response in dry or low-moisture conditions.
3. **Wet anchor** records the response in saturated or high-moisture conditions.
4. **Validation** rejects anchors that are too close together or reversed.
5. **Runtime normalization** maps raw values into a 0-100 range.
6. **Recalibration** allows probes, soil mixes, and enclosures to change over time.

## Soil Moisture Example

Many low-cost soil moisture sensors produce values that vary by probe, soil, voltage, and placement. A reference mapping can be:

```txt
normalized = clamp((raw - dry_raw) / (wet_raw - dry_raw), 0, 1) * 100
```

Some probes invert the relationship, so the calibration profile should describe direction rather than assuming it.

## Calibration Profile

```json
{
  "calibration_id": "soil-profile-v1",
  "sensor_kind": "soil_moisture",
  "raw_low": 3100,
  "raw_high": 1320,
  "low_label": "dry",
  "high_label": "wet",
  "valid_from": "2026-04-24T00:00:00Z"
}
```

## Validation Rules

- Anchors must be separated by a meaningful raw-value distance.
- Profiles should be marked incomplete until required anchors exist.
- Runtime code should surface `uncalibrated` instead of pretending precision.
- Recalibration should create a new calibration id so historical telemetry remains interpretable.

## Product Behavior

The device can use normalized moisture ranges for local decisions:

| Moisture range | Example interpretation |
| --- | --- |
| 0-20 | Very dry |
| 20-40 | Drying |
| 40-70 | Comfortable |
| 70-100 | Recently watered or saturated |

These ranges are intentionally generic. Real plant advice should account for plant species, pot size, soil mix, drainage, and environmental context.
