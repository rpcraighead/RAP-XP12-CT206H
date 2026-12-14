# Realism Augmentation Pack - XP12
## Carenado CT206H Stationair G1000 · 1.0 RC1 • FMS protection and engine calibration

Local release candidate for Linux x86-64, X-Plane 12.4.4 and the purchased Carenado XP11 G1000 v1.0. For simulation only. Keep the aircraft ZIP. Vendor activation and SASL are still required.

See [the latest simulator results](ACCEPTANCE.md) for the updated climb and cruise settings and remaining limits. For an existing RC1 installation, install the same edition again to apply the engine update. The optional shared SAR update is a separate step.

### Installation

1. Close X-Plane and Plane Maker. Extract the purchased aircraft into its own folder under Aircraft. Extract this pack separately. Start with an unmodified aircraft or a supported RAP beta. Keep the original ZIP and any previous RAP backups.
2. Run `sh Install-RAP.sh` with Python 3.10 or newer and Tk. CAP paint generation also needs libcairo.so.2. Select the folder containing CT206H_G1000.acf. Choose Standard, CAP Mission with the built-in observer, or CAP Mission linked to Air Manager.
3. Choose Check, then Install and Verify. Keep the hidden .rap-1 folder. It holds the original changed files and their checksums. If a modified file blocks an upgrade, use a new aircraft extraction to preserve the edits.
4. For grid planning, install XPPython3 and the G1000 SAR extension first. Existing users should select **Update shared CAP grids and 206 FMS protection** even if they have the earlier grid table. The aircraft installer alone does not patch the shared extension. A clean-install archive and rollback instructions are included under [Optional](Optional/README.md). The Enable 206 button adds this aircraft to that extension's shared configuration. For DF reception install the matching CAP-VSAR engine and start a scenario. Read the [operating guide](OPERATIONS.md) and [observer instructions](Observer/README.md) before use.
5. Load the plane and complete vendor activation directly in X-Plane if needed. Select the Civil Air Patrol N429CP paint for the CAP aircraft. This installer never needs a serial.

### Command line

```sh
plane="$HOME/X-Plane 12/Aircraft/Carenado CT206H RAP XP12"
python3 install.py check "$plane" cap
python3 install.py install "$plane" cap
python3 install.py verify "$plane"
```

Replace cap with standard or linked to change editions. Optional SAR integration uses `python3 sar.py enable "$HOME/X-Plane 12"`. Use disable to remove the 206 from the shared allowlist. Existing activation permissions and saved missions are preserved. Restore the aircraft with `python3 install.py restore "$plane"`. Restore leaves logs, activation and preferences intact. Beta backups are retired separately. A manually edited installation needs review before restore. Back up the aircraft before updating. Do not interrupt the installer during file replacement.

See [RC test results](ACCEPTANCE.md) for coverage. The earlier beta documents below are historical records.

### Flight guidance

Use **Plugins → RAP - XP12 → Flight guidance** or bind `rap/ct206h/guidance`. Compare active and armed lateral and vertical modes, check the selected CDI source and servo state, and review the three most recent mode combinations. The panel reads X-Plane's status channels. It cannot command the aircraft. The flight director can show guidance while servos are off.

Choose **Record CSV** or assign `rap/ct206h/record_guidance` to start or stop local logging. The aircraft's `plugins/RAP` folder holds numbered guidance files. Each recording creates a new file. Closing the panel leaves recording active. Stop explicitly to finish the file. Aircraft unload ends recording. Sampling pauses during replay or simulator pause. The recorder uses simulated flight time, samples up to five times per simulated second, and skips time gaps. No latitude, longitude or identifiers are recorded.

The recorder and live mode history are for simulator analysis. A mode can be active before the aircraft settles. An unselected or invalid guidance source can produce zeros or pegged deviations. Check cockpit annunciations and observed flight path together. See [guidance tests](GUIDANCE.md) for what was measured.

### Avionics health

Use **Plugins → RAP - XP12 → Avionics health**. The panel checks the native display buses and dimmers, backup mode, avionics master, SASL enablement, selected CDI source, flight director, servos, navdata headers, COM1 frequencies and light output. The two native popup buttons let you compare the simulator display with the cockpit. The standby attitude reference adjustment now drives the correct rotation dataref.

Two optional keyboard or button assignments are available while the aircraft is loaded.

| Command | Action |
|---|---|
| `rap/ct206h/avionics` | Show the health panel |
| `rap/ct206h/swap_com1` | Swap COM1 once and check both frequency readbacks |

Bind one swap command per button. RAP's command always targets COM1 regardless of which radio the G1000 knob selects. It leaves existing assignments, COM2 and native button behavior alone. No automatic retry occurs. Check the radio if the panel cannot confirm a transfer.

If the MFD appears blank, inspect the master and the MFD bus and brightness readings. The PFD can remain powered in backup mode while the MFD is dark. If a startup page is visible, check its native counterpart and acknowledge it manually with ENT or the rightmost softkey. The Carenado art can show old dates. RAP never dismisses the page automatically.

RAP reads the fix, radio navigation and airway file headers once on plugin enable. It compares cycle identifiers and checks the 28-day interval against the computer's UTC date. Mixed or incomplete data and special FAA/ARINC overrides require manual review. This check does not validate individual procedures, download data, or replace the vendor splash page. Reload after changing database files with X-Plane closed.

The SASL indicator confirms plugin enablement only. It cannot certify individual scripts or activation. Light percentages show simulator output values, not measured screen or exterior brightness. See [avionics checks](AVIONICS.md) for scope.

### Preflight and maintenance

Open **Plugins → RAP - XP12 → Preflight and maintenance**. Start with the engine off and the simulation running. Each check uses current readings. Click each row after inspection. An exclamation point indicates an item that needs attention. Checks are advisory and reset on taxi or flight. Aircraft loading and fuel remain under pilot control. Tank checks detect fuel presence only.

- **Preheat** reduces the simulated cold-start penalty for up to 15 simulated minutes. Ambient temperature and cylinder temperature influence available starter torque and the modeled fuel introduction time. Preheat represents a completed ground service and leaves cockpit temperature gauges untouched.
- **Clean plugs** removes modeled deposits. Rich low-speed operation builds deposits. A warmed engine at higher RPM with a leaner mixture gradually clears them. Heavier deposits produce a varying power penalty most noticeable at idle.
- **Overhaul** resets wear, fouling and time since overhaul. Lifetime hours, starts, stress seconds and service counts stay in the log. Normal running, cold starts, loading a cold engine and operating beyond modeled thresholds add wear. Wear gradually reduces available power.
- All service requires a stationary aircraft on the ground with the parking brake set, engine and starter off, and simulator unpaused outside replay. Select cleaning or overhaul twice to confirm. Maintenance affects the simulated RAP model only.

The aircraft log is stored in `plugins/RAP/condition-v2.txt`, shared across liveries. It starts at zero and tracks RAP sessions independently of the panel hour meter. RAP saves on recognized starts, approximately every 15 simulated seconds while running, after shutdown, after service and on unload. Corrupt records are preserved and the panel warns you. Save a copy and move the corrupt file aside with X-Plane closed to start fresh. Restore leaves the log in place. Session peaks can be cleared independently.

**Experimental model.** Wear and deposit rates are simulator tuning assumptions. Full modeled wear reduces available power by 8%. Plug effects begin above 18% buildup. RAP yields a setting when it detects another plugin changing it. No automatic engine failure, fuel edits or forced checklist completion.

### What changes

- The installer uses your aircraft data to build an XP12-format ACF. It updates autopilot configuration, speed references, drag, manifold pressure and fuel consumption. A single cabin station places payload at the model reference CG. Check gross weight when adding fuel or payload. Seat-by-seat loading is unavailable.
- Two cockpit objects use native X-Plane commands for pitch trim, autopilot disconnect and G1000 popups. A panel texture is copied locally from your aircraft.
- The aircraft-specific Linux plugin reports RPM, manifold pressure, fuel flow, cylinder head temperature and its trend, gross weight and true airspeed. Run time, fuel used, peaks and time above modeled thresholds accumulate in memory. Reset after loading a new situation. Fuel volume assumes 6 lb per US gallon. The counter uses 500 °F, 39 inHg or 2,500 RPM as simulation thresholds.
- The vendor plugin remains required for activation and custom systems. This package contains no vendor plugin, aircraft model, textures, audio, manuals, or activation data. The installer checks the base aircraft and cockpit inputs by SHA-256. Other vendor files must still be present.
- This release targets Linux x86-64 and X-Plane 12.4.4 with the modern avionics API. Source and a standalone condition model test are included. No flight-test automation is installed.

### Test coverage

See [Ground tests](GROUND-TEST.md) for v0.2 and [Flight test](FLIGHT-TEST.md) for the earlier v0.1 cruise calibration. Cruise samples do not establish handling, climb, stall, takeoff or landing performance. The original plugin logs warnings about optional Reality XP GTN references and legacy datarefs. VR is untested.

### Building from source on Linux

The included binary is ready to install. For a local build, set SDK to the X-Plane SDK directory containing CHeaders. Use headers with the XPLM410 avionics API.

```sh
g++ -std=c++17 -Wall -Wextra -fPIC -shared -O2 -DLIN=1 -DXPLM200=1 -DXPLM210=1 -DXPLM300=1 -DXPLM301=1 -DXPLM303=1 -DXPLM400=1 -DXPLM410=1 -I"$SDK/CHeaders/XPLM" Monitor.cpp -o Monitor.xpl
g++ -std=c++17 NavCycleTest.cpp -o nav-test && ./nav-test
g++ -std=c++17 ConditionTest.cpp -o engine-test && ./engine-test
```

Custom builds require a fresh install or a restore first. Preserve a working copy before replacing the plugin.

### After a flight

Run this from the extracted pack with the path to a completed recording.

```sh
python3 debrief.py "$plane/plugins/RAP/guidance-0001.csv"
```

Each line shows one continuous combination of servo state, CDI source and active and armed modes. The tool reports the first and last sample times, indicated altitudes and peak absolute HSI deflections. Gaps over one simulated second start new segments. Peaks include transients and invalid indications. The tool reads the recording locally and writes only to the terminal.
