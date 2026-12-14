# C206 acceptance work • 13 December 2026

## Transition from approach to search

The original crash and the repeat both faulted on X-Plane's main thread at executable offset 0x17ca624. The first failure occurred after a scenery read error. The repeat used the Map Enhancement terrain package directly for Earth nav data and its running virtual filesystem for imagery and terrain definitions. Both copies of +34−119.dsf passed archive tests and matched by SHA-256. The second run showed no DSF read error. Both simulations involved repositioning, replacing the approach with a six-fix SAR plan and an immediate read-back. Both logged a successful match before the crash. This narrows the conditions. Neither the scenery service nor a particular X-Plane API is proven to be the cause.

The 206 now refuses SAR plan activation when the pilot FMS contains any entries or cannot be checked. Preview and export remain available. This is a mitigation. It does not change the simulator binary. On a fresh isolated flight with KSAN RNAV 09 active, two ACTIVATE commands resulted in an occupied-plan warning. The approach, missed legs and hold remained on the native FPL page. The customized shared extension installer backs up the plugin. The 182 retains its existing activation policy.

## KSAN RNAV 09

The simulation used the installed navdata, scripted power and time acceleration. GPS sensitivity transitioned from terminal to LPV. Glidepath capture occurred at 2,140 ft. The coupled descent continued through 459 ft. Peak absolute deflections during coupled descent were 0.051 dot lateral and 0.495 dot vertical. The transition before glidepath capture still reached 1.35 dots laterally. TOGA disengaged the captured modes, then a NAV command re-engaged lateral guidance. Minimum altitude in the transition was 432 ft. The simulated approach sequenced to CAPUS and 3,000 ft.

The initial crossing, entry and right-hand circuit were recorded. The recorder switched from LPV telemetry to the continuous simulator log within 0.42 NM of the final pass. Nearest distances for the three passes were approximately 0.017, 0.004 and 0.010 NM. The right-hand circuit took about 348 simulated seconds. Its altitude remained within 14 ft of the selected altitude. No claim is made about current operational procedures.

## KCRQ runway 24

With the revised engine, the localizer and glideslope stayed coupled from 2,029 ft through 1,254 ft, with one flap change near 7,350 m remaining. Maximum absolute deviations during that interval were 0.071 dot lateral and 0.500 dot vertical including capture. The repeat went past the earlier reversion. TOGA cleared both modes. With scripted control inputs, the aircraft reached 1,766 ft about 32 simulated seconds later. Heading drifted to 240° true. This tests the mode change and initial climb only. The separate RNAV 09 exercise includes the missed approach and hold. Neither test proves that the original ILS reversion is fixed.

## Engine and flight model

This build changes only full-power specific fuel consumption at the two reference altitudes and the rich-mixture multiplier. It leaves the original loading station, control geometry and brake coefficient intact. All observations are simulator results. Reference material includes the purchased aircraft's Performance Tables, pages 2 and 4, and [T206H handbook, section 5](https://pdf-data.s3.us-east-2.amazonaws.com/poh/Cessna_206_Pilot_Operation_Handbook_POH.pdf). Neither a matching individual aircraft nor an identical instrument error curve has been established.

At nominal 3,600 lb, 87 KIAS, 2,500 RPM, 39 inHg, cowl flaps open and full rich, the original model averaged 1,069 ft/min and 29.97 US gal/h. The updated model averaged 1,003 ft/min, 33.78 US gal/h and 290 shaft hp over 30 seconds near 5,193 ft pressure altitude and 4.7 °C. The interpolated reference is 967 ft/min with a 34 US gal/h target. These are single climb windows. An earlier time-accelerated oscillating run was excluded.

Cruise used closed cowl flaps and 2,400 RPM. The table reports the final 15 simulated seconds per point, with standard-temperature targets. Mixture is the normalized simulator control input. It is a test setting, not an operating recommendation.

| Pressure ft | inHg | Mixture | KTAS measured / reference | US gal/h measured / reference |
|---:|---:|---:|---:|---:|
| 2,000 | 24 | 0.74 | 124.62 / 126 | 15.21 / 15.1 |
| 2,000 | 26 | 0.71 | 130.47 / 131 | 16.44 / 16.4 |
| 2,000 | 28 | 0.71 | 136.15 / 135 | 18.22 / 17.6 |
| 6,000 | 26 | 0.71 | 134.90 / 136 | 16.50 / 16.7 |

Using 0.74 throughout produced 18.91 US gal/h at the 28-inch point. The earlier build's largest cruise fuel error was 0.52 US gal/h. The updated model improves climb and peak speed error but still runs high at that point. Shaft power at cruise still falls below the tabulated percentage of maximum continuous power.

### Open performance questions

Temporary payload station changes produced measured longitudinal offsets of approximately −0.097 and +0.207 m. These bracket the simulator's loading range. The earlier direct CG requests did not take effect. The forward full-flap test reached full aft input with no stall warning and a minimum of 61.95 KIAS. Aft, a warning appeared near 58.37 KIAS with full flap and near 60.04 KIAS clean. The clean run rolled past 32° and the test stopped. These diagnostic variants used different engine settings. Minima, warning onset, and stall breaks are different measurements. The handbook lists approximate power-off indicated speeds of 39–47 KIAS full flap and 50–59 KIAS clean. The flap response and instrument calibration need further work. No stall speed is accepted.

The first two landing tests developed excessive sink. Changing the brake coefficient to 0.78 and also changing flare technique lengthened recorded roll from 584 to 679 ft against a roughly 743 ft reference. That does not isolate braking effectiveness. The wind probe returned an unavailable value, so the runway comparisons cannot establish zero-wind performance.

With the selected engine configuration and original brakes, the third scripted short-field approach crossed 50 ft AGL at 65.6 KIAS. The target was 64. Gradual power reduction produced a 5.7° pitch attitude and approximately −2.5 m/s vertical speed at the first ground sample. Rollout was 615 ft against about 743 ft. Total from 50 ft was 1,292 ft against roughly 1,405 ft. Local AGL is affected by terrain and runway slope.

A first departure was rejected for a runway excursion. A second cold start and stronger scripted rudder correction limited ground deviation to 3.7 m. At KCRQ with 20° flap, about 331 ft pressure altitude and 14.3 °C, ground roll was 1,114 ft against 931 ft. Total to 50 ft AGL was 1,806 ft against about 1,769 ft. The model reached 63.9 KIAS at liftoff and 70.9 KIAS at 50 ft, versus 64 and 74. The aircraft was about 3,600 lb. The private controller, local runway profile and environmental uncertainty limit the comparison.

## ESCON mission in LAX304B

The private test began on KCRQ runway 6 with zero RPM and zero bus voltage. It used the starter, magnetos, fuel pump, electrical and avionics controls. The engine had been running before the shutdown, so temperatures were not cold-soaked. The pilot display aligned before brake release. The screen showed the exported 16-point grid. No SAR route was activated. A private testing script flew the yoke, pedals and power, waited for each far boundary before reversing, and stepped the preview selection. The aircraft add-on contains no automated grid-turn controller. This run used the built-in observer, not the separate Air Manager hardware. The simulator ran with variable time acceleration and pauses at checkpoints. There was no taxi.

| Line | Start miss m | End miss m | Median cross-track m | 95th percentile m | Valid bearing % |
|---:|---:|---:|---:|---:|---:|
| 1 | 79.3 | 6.0 | 21.5 | 74.6 | 86.3 |
| 2 | 14.9 | 3.2 | 3.6 | 16.4 | 68.6 |
| 3 | 59.0 | 5.5 | 16.6 | 37.4 | 83.8 |
| 4 | 21.4 | 1.3 | 4.7 | 19.0 | 77.3 |
| 5 | 58.5 | 5.5 | 16.5 | 37.1 | 93.1 |
| 6 | 21.4 | 4.0 | 4.8 | 18.8 | 100.0 |
| 7 | 58.4 | 5.1 | 16.2 | 36.3 | 100.0 |
| 8 | 22.4 | 3.3 | 5.0 | 18.7 | 100.0 |

Miss distances use the nearest recorded point during that line. Cross-track statistics use samples inside the grid. Bearing availability uses elapsed simulation time. Over the full line and turn sequence, bearings were valid 84.7% of the time and the receiver was open 81.7%. The receiver flag does not measure recorded audio.

Line 5 passed approximately 0.29 NM horizontally from the beacon. The minimum reported slant range was 0.688 NM. The receiver stayed open across a gap of about 15.6 seconds between valid bearings near closest passage. This is consistent with the modeled overhead cone. The cone flag was not sampled. The closest valid bearing occurred at 0.720 NM slant range.

The eight-line search and seven reversals lasted 37 minutes 40 seconds of simulation time including the initial join. Autopilot servos stayed off. Mean airspeed was 94.7 KIAS and altitude ranged from 4,465 to 4,514 ft indicated. The MFD returned to its native page on exit. The approach and return required no repositioning after the accepted departure.

On return to KCRQ runway 24, both ILS modes remained coupled from about 3,320 ft to 478 ft indicated. The scripted controller disconnected for landing. First ground contact was 492 m past the threshold, 6.5 m from centerline, at 61.3 KIAS and 4.6° nose up. Vertical speed at that sample was −2.1 m/s. The aircraft stopped about 696 m down the runway. Shutdown recorded zero bus voltage, zero fuel flow and less than 0.001 RPM. Elapsed simulator time from electrical start preparation through shutdown was 55 minutes 46 seconds.

## Release decision

Retain release candidate status. The protected workflow completed with Map Enhancement imagery, but the underlying simulator crash has not been isolated. The initial LPV and hold tests preceded engine calibration. Stall and runway performance remain unverified. Recheck the final build with the standard scenery mount, fresh activation and the linked observer on a second PC. The G1000 SAR suite passed 236 tests. The installer passed install, upgrade, rollback and restoration checks including a byte comparison of 303 original files. The shared extension update is optional and separate from aircraft installation.

---

# Historical RC1 runs

The entries below describe earlier aircraft and plugin builds. The latest results and restrictions above supersede the historical observations.

# RC1 test record • 13 December 2026

The test platform was Linux x86-64, X-Plane 12.4.4, NVIDIA Vulkan and the owner’s CT206H G1000 v1.0. This is a local simulator release candidate. It has no certification status. All performance values below describe this simulation.

## Install and recovery

An isolated extraction of the purchase ZIP was used for installation tests. Standard, CAP and linked CAP have 6, 21 and 22 managed files respectively. The suite exercises edition changes, rejection of an edited aircraft, a simulated partial write failure, verification and removal. It compares all 303 original files after restore. It also installs over 0.1.0, 0.2.0, 0.2.1, 0.3.0 and 0.3.1, and tests the local layered preview on a copy. The aircraft and proprietary SASL are supplied by the owner. Simulator tests used an already activated isolated aircraft with the generated files applied. A fresh vendor activation and a second PC have not been tested.

## Performance observations

| Test | Observation | Interpretation |
| --- | --- | --- |
| Cruise | Four earlier runs within 1.7 KTAS and 0.5 US gal/h of the supplied table | Earlier configuration, fixed mixture setting. See FLIGHT-TEST.md for the shaft-power discrepancy. |
| Climb | 88.9 KIAS, 976 ft/min over the final ten seconds | The controller targeted the supplied 89 KIAS VY at approximately 3,600 lb. This does not establish peak climb rate. |
| Idle descent | 80.4 KIAS, 872 ft/min, approximately 10 horizontal per 1 vertical | The target was the supplied 80 KIAS glide speed. Engine at idle, not stopped. |
| Slow flight | First clean warning at 62 KIAS. Minimum observed 61.8 clean and 58.8 with full flap requested | The second run did not reproduce a stall warning. These are not measured break speeds. |
| Departure | Approximately 1,249 ft of ground roll to 68.7 KIAS at 3,248 lb | The automated pilot drifted up to 19.3 m off axis. This is not a short-field or book takeoff result. |
| Landing | Touchdown approximately 588 m beyond the simulated threshold, 59.4 KIAS and 4.1° nose up. Roughly 198 m of rollout | The prior airborne sample showed 5.1° nose up and 2.08 m/s descent. This was a long landing. No book-distance claim. |

## Mission circuit

From a stationary zero-voltage condition on KCRQ runway 6 the test used simulator quick start, a scripted departure, ESCON reception and a reversal to the runway 24 ILS. The simulator was accelerated and paused at checkpoints. The nearest valid DF reading was 0.64 NM from the seed. After manual intervention in guidance, a test controller flew the flare, stopped on the runway and shut down to zero bus voltage. There was no taxi or manual checklist endurance run.

The test used RC1 systems with the first CAP wheel display build. The packaged display correction adds per-wheel compression offsets and matches the prior installed corrected object by SHA-256. It does not change the ACF flight model. The linked bridge now determines the actual window origin. That revision still needs a live test on another display arrangement.

The first ILS tracked from about 3,329 to 1,458 ft. After the first minute, peak absolute deviations were 0.022 dots lateral and 0.117 vertical or less. Both modes reverted near 3.98 DME with servos still engaged. APR and a vertical speed intervention restored capture. A fixed-configuration repeat remained coupled past that location. TOGA cleared both modes and produced a climb from 1,244 to 1,869 ft in about 32 simulated seconds. A full published missed approach to a hold is a separate test.

## Observer and search grid

The native observer ran without an Air Manager bridge. The test toggled copilot NAV1 without changing pilot NAV1, switched FM training memories, adjusted volume and verified that removing avionics power suppressed the DF powered, bearing valid and receiver open flags. All three recovered. Transmission, headset separation and real antenna performance are outside this test.

The 182 project's 229 source tests passed. The installed extension differs from the source checkout. The simulator loaded a copy of that installed extension with the 206 added to the allowlist. The powered MFD displayed an ESCON demonstration grid, range changed and softkey 12 returned to the native display. The exported six-point, 20.09 NM FMS route matched the offline export byte for byte. A preceding OpenGL error initially caused a fallback. The separately selectable repair was tested in isolation. In the isolated profile, confirmation replaced the test flight plan. XPPython3 reported all six fixes matched on read-back. GPS sequenced to the first search leg. The simulator crashed near 33.153, −117.125. The dump shows a fault inside the simulator executable. A scenery read error for +34−119 preceded the crash. Neither observation identifies a cause. The aircraft and the SAR extension were both active.

## Follow-up and book comparison

A repeat with a single flap change around 7,350 m before the threshold kept both ILS modes through 4,696 m. Both repeat flights continued beyond the original dropout. The first controller issued two different flap settings per cycle below 5,800 m. That confounds the result. Do not infer a confirmed avionics defect or a fix.

The [T206H NAV III performance handbook, section 5](https://pdf-data.s3.us-east-2.amazonaws.com/poh/Cessna_206_Pilot_Operation_Handbook_POH.pdf) provides additional context. The following are simulation comparison points only.

- At 3,300 lb the sea-level 20 °C short-field roll is 775 ft. The simulated normal departure was roughly 474 ft longer with different flap, power, weight and runway conditions.
- At 3,600 lb the sea-level 20 °C short-field landing roll is 750 ft. The observed roughly 648 ft occurred at lower weight and with a different braking schedule.
- Near 5,000 ft and 0 °C the 3,600 lb climb table interpolates to about 1,010 ft/min at 87 KIAS. The simulated run was about 34 ft/min lower at a different indicated speed. The automated harness used 2,400 RPM, closed cowl flaps and fixed mixture. No matched-condition comparison is claimed.
- Figure 5-4 lists approximate wings-level indicated stall speeds of 50 to 59 kt clean and 39 to 47 kt full depending on CG. A simulated warning, minimum speed and aerodynamic break are different observations. The add-on uses a single cabin loading station.

## Additional approach tests

After closing the G1000 SAR page, the 206 loaded the native KSAN RNAV 09 with SARGS as transition. The MFD sequenced SARGS, GATTO and RW09. GPS sensitivity changed to LPV (11) and the vertical availability flag came on. Lateral tracking remained active. There was a transient 1.50-dot lateral deviation and 21.6° peak bank near the transition. The automated recorder paused the test on an incomplete telemetry row and resumed with a fresh sample. Glidepath capture occurred at 2,150 ft. The coupled descent continued to 818 ft over 142.5 simulated seconds with peak absolute vertical error 0.486 dot. This exercise used simulator default navdata and scripted power. The transition excursion requires further review.


The follow-on run continued the RNAV descent to about 450 ft. After TOGA and NAV selection, the sensitivity indication changed from LPV to missed approach and then to terminal. The plan sequenced to CAPUS. The aircraft reached 2,981 ft with 3,000 ft selected. Hold entry and a complete circuit remain unverified.

### Stock scenery repeat

After restarting with stock scenery, the same isolated 206 with the built-in observer activated the ESCON grid and all six fixes matched again. GPS NAV flew three tracks and two reversals, with no further route commands. The recorder started after positioning and ended just beyond GS06. It logged 559 simulated seconds, 4,426–4,497 ft MSL and a peak absolute bank of 23°. The first and second reversals were flown at about 120 KIAS. The simulation used time acceleration.

| Fix | Approximate nearest recorded distance (NM) |
| --- | ---: |
| GS01 | 0.006 |
| GS02 | 0.381 |
| GS03 | 0.202 |
| GS04 | 0.346 |
| GS05 | 0.125 |
| GS06 | 0.036 |

The autopilot rounded the corners and overshot the next line before settling. Coverage at the ends is incomplete. The trigger for the first crash remains unresolved. Both scenery and flight history changed between tests. Save the current flight plan before activating a search, and use export-only mode when continuity matters. The stock-scenery run did not test loading a search immediately after a missed approach.

### Additional slow-flight runs

With the final CAP build, mass near 1,633 kg (3,600 lb), idle power and increasing aft input, each run lasted 54 simulated seconds. The measured flap ratios were 0 and 1. Clean, the warning appeared at 61.5 KIAS and the minimum was 61.1 KIAS. Peak angle of attack was 17.3°. Full flap, no warning occurred and the minimum was 52.7 KIAS during the initial transient. Peak angle of attack was 14.3°. Both runs developed significant sink with speed oscillations. Neither established a repeatable stall break. A controlled deceleration and matched CG remain necessary for a direct handbook comparison.

### Sectional grid update • 13 December 2026

The standalone G1000 SAR suite passed 233 tests, including the generated table, all 69,456 quadrant bounds, overlap handling, knob entry and ESCON lookup. The grid upgrade was tested over the original shared files, with a second installation, restore, local edit refusal and simulated write failure. The existing workstation's shared configuration, mission, renderer and plugin files matched their original checksums after this update.

The stock-scenery simulator used the workstation's customized 182 extension with the new lookup, mission and editor files. The isolated 206 loaded LAX304B with no explicit corners. The exported 16-fix FMS route matched the installed extension's offline output. FMS knob input changed the page to LAX304C. Reloading the example restored B. The older ESCON DEMO uses a smaller box.

A separate scripted test used HDG and altitude hold near GS10 without activating the SAR route. The heading bug remained at 079° magnetic until the recorded position passed the east boundary of 117° W. The next heading selection turned the aircraft outside the box. This checks the availability of pilot-controlled turns while viewing the map. It does not demonstrate complete coverage, a full hand-flown sortie or a second live test in the 182. The earlier coupled NAV run remains a comparison of simulator mode behavior. The update adds no automatic turn logic.
