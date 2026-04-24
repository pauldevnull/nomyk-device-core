# Design Decisions

This document records the main architectural choices in the public Nomyk device-core reference. The goal is to explain the thinking behind the shape of the repo, not to mirror any private production implementation.

## Documentation First, Reference Code Second

This repository is designed as a public architecture artifact. The docs establish the durable concepts: sensor abstraction, calibration, telemetry modeling, status-light behavior, and cloud data flow.

The reference firmware exists to make those ideas concrete, but it is intentionally small. That keeps the repo useful as a teaching and portfolio artifact without becoming a stale copy of production firmware.

## Hardware Behind Interfaces

The reference firmware keeps hardware access behind sensor interfaces. This is important because plant devices often change parts over time: one revision may use a different probe, light sensor, bus layout, or power strategy.

Stable product logic should care about typed readings and quality flags, not pin numbers or register maps.

## Preserve Raw Values And Publish Normalized Values

Raw readings are useful for debugging and recalibration. Normalized readings are useful for product behavior, charts, rules, and user-facing interpretation.

The telemetry model carries both where appropriate. This makes it possible to inspect sensor behavior later without forcing every downstream consumer to understand the physical sensor.

## Treat Calibration As A Lifecycle

Soil moisture is especially sensitive to probe design, placement, soil mix, voltage, and enclosure. A hard-coded threshold may work for one setup and fail badly for another.

The public model treats calibration as a profile with anchors, validation, and an id. That gives the system room to support factory defaults, user calibration, recalibration, and historical interpretation.

## Use Quality Flags Instead Of Silent Guessing

Embedded systems often fail in partial ways: a sensor is disconnected, an ADC saturates, a calibration profile is incomplete, or a value is physically implausible.

The reference model surfaces these states with quality flags. This is better than pretending a number is precise when the device knows it is not.

## Keep Local Feedback Independent

The status light is modeled as its own decision layer. It consumes device and plant state, applies priority rules, and chooses an output state.

This keeps local feedback available even when the app, network, or cloud is unavailable. It also prevents LED behavior from being scattered across unrelated firmware paths.

## Model Cloud As A Boundary

The docs show cloud ingestion, storage, rules, app display, and config delivery as concepts. They do not name private services, endpoints, topics, auth mechanisms, or database structure.

That boundary is deliberate. The public repo should explain how a device thinks about cloud data flow without exposing operational details or requiring future private implementation changes to be reflected here.

## Version Public Contracts

Telemetry and configuration schemas include explicit schema versions. Firmware, backend systems, examples, and docs can then evolve with compatibility in mind.

For a device fleet, versioned contracts are more durable than relying on one implicit payload shape forever.

## Avoid Product-Specific Secrets And Business Logic

This repo avoids production provisioning, credentials, commercial dashboard code, private infrastructure, manufacturing files, and exact production firmware.

The public reference should demonstrate engineering judgment without increasing operational risk.

## Prefer Portable Reference Code

The C++ reference uses standard-library features and a small CMake project. It avoids device SDK dependencies so readers can understand and test the architecture on a normal development machine.

Real firmware could be adapted to Arduino, ESP-IDF, Zephyr, or another runtime while preserving the same boundaries.
