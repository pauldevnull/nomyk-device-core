# Roadmap

This public repository is meant to stay stable. It should document architectural ideas that outlive the private product implementation.

## Near Term

- Add more reference firmware tests for telemetry serialization.
- Add schema validation examples for more negative cases.
- Add optional rendered diagram assets if GitHub Mermaid rendering is not enough.

## Later

- Add a hardware-agnostic provisioning design note.
- Add a sleep/wake power-state diagram.
- Add simulated sensor replay for reference firmware.
- Add a transport abstraction example for MQTT or HTTPS without real endpoints.

## Out of Scope

- Production provisioning code.
- Private cloud deployment templates.
- Commercial dashboard source.
- Real device fleet data.
- Manufacturing files.
- Exact production firmware.

## Maintenance Rule

Update this repo when a concept becomes clearer, not every time private firmware changes. The public repo should age like a system design document, not like a mirror.
