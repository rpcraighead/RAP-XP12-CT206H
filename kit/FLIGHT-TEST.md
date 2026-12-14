# RAP XP12 · CT206H G1000 cruise test

Linux x86-64 · X-Plane 12.4.4 · RAP 0.1.0 beta

Reference values come from the 2,000 and 6,000 ft standard-temperature tables in the owner's CT206H G1000 Performance tables PDF, pages 2 and 4. Deltas are simulated minus book.

| Target ft | inHg | Book KTAS | Sim KTAS | Δ kt | Book US gal/h | Sim US gal/h | Δ US gal/h |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 2,000 | 24 | 126 | 124.3 | -1.7 | 15.1 | 14.6 | -0.5 |
| 2,000 | 26 | 131 | 130.2 | -0.8 | 16.4 | 16.4 | +0.0 |
| 2,000 | 28 | 135 | 136.3 | +1.3 | 17.6 | 18.1 | +0.5 |
| 6,000 | 26 | 136 | 134.6 | -1.4 | 16.7 | 16.4 | -0.3 |

## How the tests ran

Each run began airborne off San Diego. A private test plugin initialized position, attitude and velocity once per point. It set payload to reach 3,600 lb during setup, then let fuel burn. It adjusted the flight controls to maintain pressure altitude and wings level, with 2,400 RPM, closed cowl flaps and the indicated manifold pressure. The flight model determined subsequent airspeed. The plugin is excluded from the pack.

The table uses arithmetic means over the last 15 simulated seconds of each test window. The speed change below is the final reading minus the first in that interval. Values are short samples. The 2,000 ft points cover the calibration range. The 6,000 ft point checks a second altitude.

| Actual ft | °C | lb | inHg | RPM | Speed change, kt | Sim shaft hp | Book % MCP |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 2,001 | 11.0 | 3,599 | 24.00 | 2400 | +0.15 | 156.1 | 59 |
| 2,002 | 11.0 | 3,598 | 26.00 | 2400 | +0.54 | 175.2 | 64 |
| 2,002 | 11.0 | 3,598 | 28.00 | 2400 | +0.57 | 193.9 | 69 |
| 6,002 | 3.1 | 3,598 | 26.00 | 2400 | +0.58 | 175.3 | 65 |

## Limits

The book specifies recommended lean. Testing used a repeatable mixture lever position of 0.85 without verifying peak turbine inlet temperature. Fuel flow comes from engine fuel mass flow using 6 lb per US gallon. The native G1000 can show a slightly different number, such as 14.9 instead of 14.6 at 24 inHg. Simulated shaft power is below what the book percentages imply at a 310 hp rating. For example, 64% implies about 198 hp. Matching speed or fuel flow alone does not validate engine output. No ground roll, stall, climb, range, landing, failures or full avionics suite tests are claimed. For simulator use only.

Tested aircraft SHA-256 `42edd9620fa62c7b2cd31be3ceec9688df301559ae7f9fca38924f919d599853`
