# Visual Guide

This guide collects the main diagrams for the public Nomyk device-core reference. The diagrams are conceptual and intentionally omit production endpoints, credentials, private infrastructure, and commercial firmware details.

## System Overview

```mermaid
flowchart LR
  subgraph Device
    Sensors[Plant and environment sensors]
    Adapters[Sensor adapters]
    Calibration[Calibration and normalization]
    Runtime[Device runtime]
    Status[Status light]
    Queue[Telemetry queue]
  end

  subgraph CloudBoundary[Cloud boundary]
    Ingest[Telemetry ingestion]
    Config[Config delivery]
    Insights[Rules and insights]
  end

  Sensors --> Adapters
  Adapters --> Calibration
  Calibration --> Runtime
  Runtime --> Status
  Runtime --> Queue
  Queue --> Ingest
  Ingest --> Insights
  Config --> Runtime
```

## Device Loop

```mermaid
flowchart TD
  Tick[Scheduled sample tick] --> Read[Read sensor adapters]
  Read --> Raw[Preserve raw readings]
  Raw --> Calibrate[Apply calibration profiles]
  Calibrate --> Quality[Assign quality flags]
  Quality --> State[Classify device and plant state]
  State --> LED[Choose status-light frame]
  Quality --> Telemetry[Build telemetry envelope]
  Telemetry --> Send{Network available?}
  Send -->|yes| Publish[Publish to cloud boundary]
  Send -->|no| Queue[Queue or drop by policy]
```

## Telemetry Shape

```mermaid
flowchart TB
  Envelope[Telemetry envelope]
  Envelope --> Version[Schema version]
  Envelope --> Identity[Synthetic device id]
  Envelope --> Time[Recorded timestamp]
  Envelope --> Sequence[Sequence number]
  Envelope --> Readings[Readings array]
  Envelope --> DeviceStatus[Device status]

  Readings --> Kind[Reading kind]
  Readings --> Value[Normalized value]
  Readings --> Raw[Optional raw value]
  Readings --> Quality[Quality flag]
  Readings --> CalibrationId[Calibration id]
```

## Calibration Lifecycle

```mermaid
stateDiagram-v2
  [*] --> DefaultProfile
  DefaultProfile --> DryAnchorCaptured: capture dry anchor
  DryAnchorCaptured --> WetAnchorCaptured: capture wet anchor
  WetAnchorCaptured --> Validating
  Validating --> Active: anchors valid
  Validating --> Incomplete: anchors invalid
  Incomplete --> DryAnchorCaptured: recapture
  Active --> Active: normalize readings
  Active --> Retired: new profile created
  Retired --> [*]
```

## Status-Light Priority

```mermaid
flowchart TD
  Inputs[Device and plant context] --> Fault{Sensor fault?}
  Fault -->|yes| FaultState[Fault indication]
  Fault -->|no| Setup{Provisioning or connecting?}
  Setup -->|yes| SetupState[Setup indication]
  Setup -->|no| Quiet{Quiet hours?}
  Quiet -->|yes| QuietState[Dim or off]
  Quiet -->|no| Plant{Plant state}
  Plant --> Dry[Dry indication]
  Plant --> Healthy[Healthy indication]
  Plant --> Saturated[Saturated indication]
```

## Cloud Boundary

```mermaid
sequenceDiagram
  participant Device
  participant Ingest as Cloud ingestion boundary
  participant Store as Storage concept
  participant Rules as Rules concept
  participant App as App concept

  Device->>Ingest: telemetry envelope
  Ingest->>Store: validated readings
  Ingest->>Rules: normalized event
  Rules->>App: derived plant/device status
  App->>Ingest: safe config update
  Ingest->>Device: device config
```

## Source Diagrams

The raw Mermaid sources are also available in `diagrams/`:

- `system-overview.mmd`
- `device-internals.mmd`
- `telemetry-flow.mmd`
- `calibration-lifecycle.mmd`
- `led-state-machine.mmd`
