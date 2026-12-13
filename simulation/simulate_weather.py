#!/usr/bin/env python3
"""Generate demo weather-station JSON readings without ESP32 hardware."""

import argparse
import json
import math


def simulated_reading(second: int) -> dict:
    return {
        "timestamp_ms": second * 1000,
        "temperature_c": round(29.0 + 3.0 * math.sin(second / 30.0), 2),
        "humidity_percent": round(62.0 + 12.0 * math.sin(second / 45.0), 1),
        "pressure_hpa": round(1012.0 + 4.0 * math.sin(second / 90.0), 2),
        "altitude_m": round(120.0 + 5.0 * math.sin(second / 90.0), 1),
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--samples", type=int, default=12)
    parser.add_argument("--interval-seconds", type=int, default=5)
    args = parser.parse_args()
    if args.samples <= 0 or args.interval_seconds <= 0:
        parser.error("samples and interval must be greater than zero")
    rows = [simulated_reading(i * args.interval_seconds)
            for i in range(args.samples)]
    print(json.dumps(rows, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
