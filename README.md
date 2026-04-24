# nomyk-device-core

Public reference architecture for a connected plant-sensing device.

Nomyk is a plant hardware project built around durable embedded-systems ideas: sensor abstraction, calibration, telemetry modeling, local status feedback, and cloud data flow. This repository is a public, portfolio-friendly subset that explains those ideas without exposing private production firmware, endpoints, credentials, infrastructure, or dashboard code.

## What This Repo Shows

- How a plant-sensing device can separate hardware adapters from product logic.
- How raw sensor readings become calibrated, typed telemetry.
- How local LED behavior can communicate device and plant state without requiring a screen.
- How cloud ingestion can be modeled without publishing private infrastructure.
- How to document an IoT product as a maintainable system instead of a single sketch.

## Repository Map

```txt
nomyk-device-core/
  docs/                 Architecture notes and design rationale
  diagrams/             Mermaid diagrams for system and state flows
  examples/             Safe example payloads for schemas and docs
  schemas/              Public JSON Schemas for telemetry and device config
  reference-firmware/   Small C++ reference implementation
```

## Public Scope

This repo intentionally contains generic reference material only. It does not include:

- production API URLs, credentials, certificates, or auth flows
- private cloud infrastructure configuration
- real user, plant, or device data
- proprietary dashboard code
- exact commercial firmware
- manufacturing files or commercial BOM details

## Start Here

1. Read [Architecture](docs/architecture.md) for the system shape.
2. Review [Telemetry Model](docs/telemetry-model.md) and [Calibration](docs/calibration.md) for the data pipeline.
3. Open the Mermaid diagrams in `diagrams/` with any Mermaid-compatible viewer.
4. Inspect `examples/` for safe payloads that match the public schemas.
5. Browse [reference-firmware](reference-firmware/README.md) for a dependency-free C++ sketch of the device loop.

## Reference Firmware

The `reference-firmware` directory is not production firmware. It is deliberately small, portable C++ that demonstrates:

- sensor interfaces
- calibration profiles
- telemetry envelope construction
- status-light state selection
- a simple read-calibrate-publish loop

The code is meant to be readable and adaptable to Arduino, ESP-IDF, Zephyr, or another embedded environment.

## License

MIT. See [LICENSE](LICENSE).
