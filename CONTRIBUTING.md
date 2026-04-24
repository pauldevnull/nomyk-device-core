# Contributing

Thanks for your interest in improving `nomyk-device-core`.

This repository is a public reference architecture, not the private production Nomyk codebase. Contributions should improve the clarity, portability, and safety of the public reference.

## Good Contributions

- Documentation improvements.
- Mermaid diagram corrections.
- Safer or clearer JSON Schema examples.
- Portable reference firmware improvements.
- Tests for calibration, telemetry, and status-light behavior.
- Small examples that demonstrate public concepts without production dependencies.

## Out of Scope

Please do not contribute:

- secrets, tokens, certificates, or real device credentials
- production URLs, MQTT topics, account identifiers, or cloud infrastructure
- real user, plant, or device data
- proprietary dashboard code
- exact commercial firmware copied from a private implementation
- manufacturing files or private BOM details

## Development Checks

From the repository root:

```sh
python -m json.tool schemas/telemetry.schema.json
python -m json.tool schemas/device-config.schema.json
python -m json.tool examples/valid-telemetry.json
python -m json.tool examples/device-config.json
python -m pip install -r requirements-dev.txt
python scripts/validate_examples.py
```

From `reference-firmware/`:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## Design Rule

When adding material, ask: is this stable, generic, and safe to publish?

If the answer is unclear, leave it out or describe the concept at a higher level.
