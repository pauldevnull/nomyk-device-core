# Cloud Data Flow

The public reference treats cloud services as a boundary rather than an implementation. The device needs only a small set of concepts:

- publish telemetry
- receive safe configuration
- report lifecycle events
- handle intermittent connectivity

## Conceptual Flow

```mermaid
sequenceDiagram
  participant Device
  participant Ingest as Cloud ingestion
  participant Store as Time-series storage
  participant Rules as Rules / insights
  participant App as User app

  Device->>Ingest: telemetry envelope
  Ingest->>Store: validated readings
  Ingest->>Rules: normalized event
  Rules->>App: derived plant/device status
  App->>Ingest: config update
  Ingest->>Device: safe device config
```

## Device Responsibilities

- Validate required config before applying it.
- Queue or drop telemetry according to memory limits.
- Preserve sequence numbers across reconnects when practical.
- Keep private network credentials out of telemetry payloads.
- Surface degraded network state locally.

## Cloud Responsibilities

- Authenticate devices.
- Validate schema versions.
- Reject malformed telemetry.
- Store raw and normalized readings.
- Separate ingestion time from device-recorded time.
- Deliver only safe configuration back to devices.

## Public Omission Boundary

This repository does not publish private routes, topics, certificates, account identifiers, IAM policies, database names, deployment configuration, or production auth logic. The diagrams show architectural flow only.
