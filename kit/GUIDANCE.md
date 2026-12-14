# Flight guidance • RAP 0.3.1 beta

For simulation only. The live panel and recorder observe X-Plane. The native avionics and aircraft plugins retain control. Keep the licensed Carenado installation and SASL in place. Flight model settings are unchanged from 0.2.1.

## Reading a recording

Start the recorder before selecting a mode. Use the cockpit annunciations to verify the source, armed modes and active modes. Stop recording and open the newest numbered guidance CSV in a spreadsheet. Plot indicated altitude against selected altitude and compare deviations before and after capture. Exclude repositioning, replay and time discontinuities.

- Mode channels from HDG through PIT use 0 for inactive, 1 for armed and 2 for active. Servos and flight director state are separate.
- Source 0 selects NAV1, 1 selects NAV2 and 2 selects GPS1. GS_GP reports the shared approach channel. VPATH reports vertical navigation separately.
- Lateral and vertical dots describe pilot HSI indications. Read the flags, source and cockpit display before interpreting them. GPS cross-track error is in nautical miles. The VNAV error channel is in feet.
- Keep recordings outside the aircraft folder before removing RAP. Files stay local and can grow during long flights.

## Airborne checks in X-Plane 12.4.4 on Linux

The 0.2.1 baseline used scripted airborne starts, simulator instruments, fixed power by segment and normal autopilot commands. An early engagement during repositioning caused a transient descent. Only stabilized portions are used for climb averages.

- With 112° selected, mean indicated heading was 110.93°. With +650 ft/min selected, mean climb was +622 ft/min over 56 seconds. ALT became active near 3,508 ft and indicated altitude reached 3,599 ft against 3,600 selected.
- KSAN ILS 09 simulation, cycle 2406. The localizer captured before the glideslope. Descent began near 2,039 ft. Across 113 seconds of coupled tracking, peak absolute HSI deviations were 0.071 lateral and 0.492 vertical dots. After the first 30 seconds the peaks were 0.032 and 0.151 dots.

### RNAV 09 • v0.3.0

- SARGS transition. GPS1 NAV captured and VPATH armed, then activated at 3,249 ft. For the first 118 seconds of that descent, peak absolute GPS cross-track error was 0.006 NM and mean vertical speed was −514 ft/min. During sequencing, indicated altitude leveled near 2,170 ft against a displayed 2,100 ft constraint. HSI lateral deviation reached 1.68 dots and the aircraft banked left about 20°. The FMS vertical error channel stayed near one foot through the turn. It cannot establish constraint compliance on its own.
- The tester intervened with HDG and ALT for about seven seconds and reselected APR on the leg to GATTO. The lateral change at the fix requires a repeat with different entries before assigning a cause. Continuous coupling through the fix remains unverified.
- GATTO and final. GP armed twice and never became active. GPS lateral guidance sequenced to RW09 while ALT held near 2,170 ft on the first pass. A separate vectors-to-final run held near 1,930 ft through 4.95 NM remaining. The vertical indication read zero during both armed segments. These are the pre-patch results. See the 0.3.1 test below.

### Recorder checks and limits

The recorder saved 2,447 rows. A second logger sampled the same simulator channels independently. Of 679 paired servo-on samples within 50 ms in the later test sequence, 678 agreed on servo state, source and all five checked mode channels. The pair at the APR command differed on NAV and GP arming. The next RAP sample showed NAV active and GP armed. Maximum paired differences were under 0.46 ft indicated altitude and 0.005 dots on either axis.

An earlier run crashed during automated procedure selection after repositioning with an approach loaded. The cause is unknown. The retry used a different order and exited normally. This beta has no automated flight controls. The tests did not cover missed approaches, landing, current navdata or full IFR operation.

### 0.3.1 • powered receiver retest

The converted 206 had zero assigned bus bits and zero load for the WAAS receiver. This patch matches the GPS1 bus mask (3) and the stock G1000 172 receiver load (0.1 A). No SASL or autopilot code changed. The simulator reported LPV sensitivity (11) and GPS vertical guidance available (1) on RNAV 09 via vectors to final at KSAN. GP armed in ALT and captured near GATTO at 1,940 ft. Test power was reduced after capture. The flight director and servos controlled the coupled descent.

Across 460 samples over 113.8 simulated seconds, indicated altitude fell from 1,940 ft to 776 ft. Peak absolute pilot HSI deviations were 0.052 dots lateral and 0.497 dots vertical or less. After the first 30 seconds the respective peaks were 0.028 and 0.152 dots or less. Mean vertical speed during that later interval was −655 ft/min. Indicated speed increased to 122 kt. This was an airborne guidance test with scripted power, ending before landing.

Only the vectors-to-final LPV entry was retested. SARGS sequencing, other approaches, electrical failures, missed approaches and landing remain unverified. This test used the same simulator and data cycle as the 0.3.0 baseline. The new entry started farther out. The improvement is consistent with restored WAAS power. No vendor code was changed.
