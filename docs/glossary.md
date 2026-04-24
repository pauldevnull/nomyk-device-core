# Glossary

This glossary explains the embedded and IoT vocabulary used throughout the public Nomyk device-core reference.

## ADC

Analog-to-digital converter. An ADC turns an analog voltage into a number the microcontroller can read. Soil moisture probes often appear to firmware as ADC readings.

## Adapter

A small software boundary around hardware-specific behavior. A sensor adapter may know about an ADC pin, I2C address, or timing rule, while the rest of the system only sees a typed reading.

## Calibration

The process of mapping raw sensor values into meaningful units or normalized ranges. For soil moisture, calibration usually needs at least dry and wet anchors.

## Calibration Anchor

A known physical reference point used to interpret future readings. Example: a dry soil reading and a saturated soil reading for the same probe.

## Cloud Boundary

The conceptual edge between the device and backend services. In this repo, the boundary is described without private URLs, auth flows, topics, or infrastructure.

## Device Configuration

Safe settings that can influence device behavior, such as sampling interval, telemetry interval, brightness, quiet hours, and calibration profiles.

## Edge Device

A physical device that performs work near the real-world system it observes. A plant sensor is an edge device because it measures local conditions before sending summarized telemetry.

## Firmware

Software that runs on the device microcontroller. Firmware usually manages sensors, timing, local storage, networking, power behavior, and status indication.

## I2C

A common two-wire digital bus used to connect sensors to a microcontroller. Temperature, humidity, and light sensors often use I2C.

## JSON Schema

A machine-readable contract for JSON documents. This repo uses JSON Schema to describe public telemetry and device configuration payloads.

## Normalized Value

A value converted into a consistent range or unit. For example, a raw ADC moisture reading can become a 0-100 percent moisture estimate.

## Provisioning

The process of preparing a device for use, often by giving it network settings and associating it with an account or installation. This public repo discusses provisioning only as a concept.

## Quality Flag

Metadata that explains how trustworthy a reading is. Examples include `ok`, `uncalibrated`, `out_of_range`, and `sensor_fault`.

## Quiet Hours

A user or product setting that reduces or disables visible device feedback during a local time window.

## Raw Reading

The direct output from a sensor or hardware adapter before calibration. Preserving raw readings helps debugging and later interpretation.

## Status Light

A local LED or light pipe used to communicate device state, plant state, setup status, and faults without requiring an app.

## Telemetry

Structured data emitted by a device to describe measurements and device state at a point in time.

## Telemetry Envelope

The outer structure around telemetry readings. It usually contains schema version, device id, firmware version, timestamp, sequence number, readings, and device status.

## Uptime

How long the device has been running since boot. Uptime can help identify resets, power problems, and firmware stability issues.
