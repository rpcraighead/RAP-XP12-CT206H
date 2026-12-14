# CAP-VSAR integration

The installer includes the mission status plugin, antenna profile, ESCON scenario and grid example in both CAP editions. See OPERATIONS.md in the release. The separate CAP-VSAR receiver engine must supply the datarefs described below. Only use ct206h-df.patch with the matching previous engine revision listed in ct206h.json. The installer does not modify global receiver code.

RC1 adds a visual belly array, estimated 12 lb installation mass and 0.001 additional fuselage drag coefficient. These values are simulation assumptions. See the following notes for historical tests and model provenance. Statements about missing geometry, equipment or Air Manager ownership apply to the earlier builds.

## Earlier integration notes

## Read-only datarefs under rap/capvsar/

* df_available indicates discovery of the power, validity and scenario references. It cannot detect a stalled provider.
* bus_volts reads the first electrical bus. electrical_ready requires the avionics switch and at least 10 V, matching both DF panels.
* df_powered combines electrical readiness and the engine's power input. The engine can default to powered without a panel connected.
* bearing_valid and receiver_open require DF power and an active scenario. Use bearing_valid before displaying cap/df/bearing_rel because the last numeric bearing can persist after shutdown. Use receiver_open for instantaneous reception. A held bearing can outlast reception.

## KSAN ground checks, 2026-12-13

X-Plane 12.4.4 loaded an isolated copy of the installed engine with an offline simulated 121.5 MHz beacon west of the aircraft. The profile distinguishes the tested engine hash from the repository source hash. The project Lua harness drove panel inputs using simulator bus and avionics readings. It replayed captured bearing, signal and reception through the panel callbacks. Panel timers were accelerated. No live Air Manager transport or instructor console was used.

Both Becker SAR-DF 517 and Rhotheta RT-600 passed start and off/on cycles for the DF breaker, mission master and simulator avionics. Bus voltage remained 28.5 V. Actual undervoltage remains untested. GMA 1347 copilot COM2 and COM1 selection left pilot COM1 unchanged. COM3 set the FM microphone and monitor variables and the audio breaker cleared both. This covers control state only. Headset sound and transmissions remain unverified.

Both sim/GPS/g1000n1_ap and sim/GPS/g1000n3_ap engaged servos and produced flight director mode 2 on the ground. The existing CAP-VSAR mapping remains unchanged. No automatic flight authority was enabled. Airborne qualification, measured CT206H antenna geometry, equipment mass and drag remain open.

## ESCON C-1 installation and observer station

ESCON-C1.json carries the project's Palomar exercise with its original ELT, multipath, radio horizon and cone settings plus the 206 installation effects. The test instance serves that payload over loopback. The shared exercise database and normal station network settings are untouched. For another exercise keep airframe_shadowing enabled to model installation loss. An instructor can turn it off.

The receiver model uses a nominal centerline belly mount. The CT206H ACF gives a 17.94 ft half span, 5.18 ft root chord, 3.832 ft maximum fuselage width and 23.312 ft body length. Wing root height minus minimum body height gives the 4.67 ft vertical separation estimate. The model simplifies the wing and fuselage to softened rectangular masks. The 1.25 ft edge softness and 24 dB maximum are training values. No tail-specific antenna survey, calibrated losses, added external mesh, mass or drag are implied.

The installed DF engine reads plugins/RAPMission/antenna.json for CT206H_G1000.acf. The supplied patch records changes against this workstation's original engine. Avoid applying it to other versions without checking compatibility. The RT-600 has no user mounting selector. Its effective installation is bottom on this profile even if the generic panel input cap/df/mounting reads zero. For the selectable Becker, choose BOTTOM. An incorrect Becker mount mirrors the indicated bearing.

Air Manager uses the existing MO Station (RT-600) layout at 3640,0 on DP-1. It includes the streamed MFD, GMA 1347, RT-600, TDFM-136B, guarded master and breaker panel. The stream can lag the aircraft. A held bearing is independent of receiver audio. No live FM transmission or instructor-network test was performed.
