# Test Results

**Status: not yet tested.** Record only what you observe on the real prototype; leave blank until then.

Sensor logic level: uncovered = not measured, covered = not measured
Threshold used: 1500 ms (default, untuned)

| # | Test condition | Expected | Actual observation | Pass / Needs improvement |
|---|---|---|---|---|
| 1 | Power-up | Outputs start off | | |
| 2 | Open-eye / normal | Alert stays off | | |
| 3 | Brief closure/cover | No alert | | |
| 4 | Prolonged closure/cover | LED + buzzer on after threshold | | |
| 5 | Recovery | Alert clears when normal returns | | |
| 6 | Repeatability (repeat each several times) | Consistent | | |

Notes: none yet
