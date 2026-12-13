import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "simulation"))
from simulate_weather import simulated_reading


class WeatherSimulationTests(unittest.TestCase):
    def test_reading_fields(self):
        row = simulated_reading(0)
        self.assertEqual(row["timestamp_ms"], 0)
        for field in ("temperature_c", "humidity_percent",
                      "pressure_hpa", "altitude_m"):
            self.assertIn(field, row)

    def test_realistic_ranges(self):
        for second in range(0, 600, 5):
            row = simulated_reading(second)
            self.assertTrue(0 <= row["humidity_percent"] <= 100)
            self.assertTrue(900 <= row["pressure_hpa"] <= 1100)
            self.assertTrue(-10 <= row["temperature_c"] <= 50)


if __name__ == "__main__":
    unittest.main()
