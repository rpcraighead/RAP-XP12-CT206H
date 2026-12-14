# RAP 0.2.1 · Avionics ground tests

## Scope

The test aircraft was a private copy of the activated CT206H G1000 at KSAN. X-Plane 12.4.4-r2 ran on Linux x86-64 with the Carenado and RAP aircraft plugins and a separate instrumented test plugin. Other global add-ons and hardware were isolated. The test plugin is excluded from the pack.

## Navigation and display status

RAP identified default cycle 2406 as expired with a UTC rollover on July 11, 2024. The standalone cycle test covers the effective date, rollover boundary, year and cycle numbering, absent headers, custom data, mismatched cycles and an ARINC override. This is a header check only. Verify the native MFD before using simulator procedures. No navigation data is installed by RAP.

## Radio transfer

The dedicated COM1 command checks active and standby frequency values after one native radio command. It never resends automatically. A duplicate request in the same update is coalesced. This is an optional assignment and does not change the native G1000 COM button or the radio selected for tuning.

Sixteen individual RAP commands produced 16 verified exchanges. Two pairs issued in the same frame produced one exchange per pair. A master-off attempt left both frequencies unchanged. The test used the simulator command API and checked active and standby readbacks. This does not establish reliability for arbitrary hardware or button drivers.

## Standby instrument

The XP11 standby attitude object had a misspelled rotation dataref. Its corrected rotation now uses the valid pitch adjustment reference already used by the corresponding translation. The two references now share a name, reducing the distinct object references from 325 to 324. All 324 resolved at runtime. Simulated adjustment moved the reference bar through both limits. The ACF and flight tuning are unchanged from v0.2.0.

## Night checks

CDI selection cycled from GPS to NAV1, NAV2 and back. The flight director and servos responded to commands on the ground. With the avionics master off the bus reading could remain at 100 percent. RAP therefore displays a separate master warning. The backup indicators responded to the red display reversion command.

In a fixed forward night view, switching taxi and landing lights on separately or together gave no clear increase in runway illumination. The wing lamps were visible outside. The simulator reported 100 percent light output with the switches on and zero with them off. Treat projected lighting as an open issue. This version does not replace the lighting objects.

## Limits

These checks do not validate external avionics panels, other avionics overlays, an airborne autopilot capture, IFR approach guidance or XP12 builds other than the one tested. The encrypted Carenado plugin is still required. The release leaves SAR settings, existing key assignments and navigation data untouched.

## Reload warning

Using the developer reload without art produced an XPLMFlightLoopRecord cleanup warning for RAP and separate warnings for SASL. The warning remained with the explicit flight-loop API. After reload, the panel opened, both screens reported values and a fresh COM1 swap was verified. Normal simulator shutdown completed cleanly. The cause of the reload warning remains unresolved.
