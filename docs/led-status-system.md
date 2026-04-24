# LED Status System

A plant device should be understandable without opening an app. The LED system provides local feedback for setup, network, sensor health, and plant condition.

## Design Goals

- Be calm during normal operation.
- Reserve urgent patterns for actionable faults.
- Avoid bright animations during quiet hours.
- Let temporary events override ambient state briefly.
- Return to plant-status ambience after events expire.

## State Classes

| Class | Purpose | Examples |
| --- | --- | --- |
| Lifecycle | Device setup and connectivity | booting, provisioning, connecting |
| Plant status | Ongoing plant condition | comfortable, dry, saturated |
| Event | Short-lived feedback | reading captured, telemetry sent |
| Fault | Actionable device issue | sensor fault, network unavailable |
| Quiet | Reduced brightness or off | quiet hours, user-disabled light |

## Priority

Fault states outrank setup states. Setup states outrank plant ambience. Event states temporarily override ambience but do not hide serious faults.

```txt
fault > setup/connectivity > event > plant ambience > off
```

## Reference States

| State | Color idea | Motion idea |
| --- | --- | --- |
| `booting` | soft white | slow pulse |
| `provisioning` | blue | breathe |
| `connecting` | cyan | short pulse |
| `healthy` | green | still or slow glow |
| `dry` | amber | gentle pulse |
| `saturated` | blue | still |
| `sensor_fault` | red | repeating blink |
| `quiet` | off or very dim | none |

The exact palette is product design, not protocol. The durable concept is the state machine and priority model.

See [led-state-machine.mmd](../diagrams/led-state-machine.mmd).
