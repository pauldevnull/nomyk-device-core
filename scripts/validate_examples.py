#!/usr/bin/env python3
"""Validate public example payloads against public JSON Schemas."""

from __future__ import annotations

import json
from pathlib import Path
from typing import Any

from jsonschema import Draft202012Validator, FormatChecker
from jsonschema.exceptions import ValidationError


ROOT = Path(__file__).resolve().parents[1]


def load_json(path: Path) -> dict[str, Any]:
    with path.open("r", encoding="utf-8") as handle:
        return json.load(handle)


def validate(schema_path: Path, example_path: Path) -> None:
    schema = load_json(schema_path)
    example = load_json(example_path)
    validator = Draft202012Validator(schema, format_checker=FormatChecker())
    validator.validate(example)


def expect_invalid(schema_path: Path, example_path: Path) -> None:
    try:
        validate(schema_path, example_path)
    except ValidationError as error:
        location = ".".join(str(part) for part in error.absolute_path) or "<root>"
        print(f"expected invalid: {example_path.name} at {location}: {error.message}")
        return

    raise AssertionError(f"{example_path} unexpectedly matched {schema_path}")


def main() -> int:
    telemetry_schema = ROOT / "schemas" / "telemetry.schema.json"
    config_schema = ROOT / "schemas" / "device-config.schema.json"

    validate(telemetry_schema, ROOT / "examples" / "valid-telemetry.json")
    print("valid: valid-telemetry.json")

    validate(config_schema, ROOT / "examples" / "device-config.json")
    print("valid: device-config.json")

    expect_invalid(
        telemetry_schema,
        ROOT / "examples" / "invalid-telemetry-missing-quality.json",
    )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
