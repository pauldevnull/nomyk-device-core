#include "telemetry/Telemetry.h"

#include <iomanip>
#include <sstream>

namespace nomyk {
namespace {

std::string escapeJson(const std::string& value) {
  std::ostringstream out;
  for (const char character : value) {
    switch (character) {
      case '"':
        out << "\\\"";
        break;
      case '\\':
        out << "\\\\";
        break;
      case '\n':
        out << "\\n";
        break;
      default:
        out << character;
        break;
    }
  }
  return out.str();
}

void appendQuoted(std::ostringstream& out, const std::string& key, const std::string& value) {
  out << "\"" << key << "\":\"" << escapeJson(value) << "\"";
}

void appendReading(std::ostringstream& out, const Reading& reading) {
  out << "{";
  appendQuoted(out, "kind", toString(reading.kind));
  out << ",";
  appendQuoted(out, "unit", toString(reading.unit));
  out << ",\"value\":" << std::fixed << std::setprecision(2) << reading.value;
  out << ",";
  appendQuoted(out, "quality", toString(reading.quality));

  if (reading.raw.has_value()) {
    out << ",\"raw\":{";
    appendQuoted(out, "kind", reading.raw->kind);
    out << ",\"value\":" << std::fixed << std::setprecision(2) << reading.raw->value;
    out << "}";
  }

  if (!reading.calibrationId.empty()) {
    out << ",";
    appendQuoted(out, "calibration_id", reading.calibrationId);
  }

  out << "}";
}

}  // namespace

std::string toJson(const TelemetryEnvelope& envelope) {
  std::ostringstream out;
  out << "{";
  appendQuoted(out, "schema_version", envelope.schemaVersion);
  out << ",";
  appendQuoted(out, "device_id", envelope.deviceId);
  out << ",";
  appendQuoted(out, "firmware_version", envelope.firmwareVersion);
  out << ",";
  appendQuoted(out, "recorded_at", envelope.recordedAt);
  out << ",\"sequence\":" << envelope.sequence;
  out << ",\"readings\":[";

  for (std::size_t index = 0; index < envelope.readings.size(); ++index) {
    if (index > 0) {
      out << ",";
    }
    appendReading(out, envelope.readings[index]);
  }

  out << "],\"device_status\":{";
  out << "\"battery_percent\":" << envelope.status.batteryPercent;
  out << ",\"network_rssi_dbm\":" << envelope.status.networkRssiDbm;
  out << ",\"uptime_seconds\":" << envelope.status.uptimeSeconds;
  out << "}}";

  return out.str();
}

}  // namespace nomyk
