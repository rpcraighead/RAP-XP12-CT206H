# Stationair RAP 1.0 RC1 • simulator operating guide

For desktop simulation only. Use the purchased aircraft's procedures for its controls and limitations. This guide covers the add-on. The CAP example is a fictional exercise box and does not establish terrain clearance.

## Before starting

1. Choose the converted G1000 Stationair and the N429CP paint for the CAP example. Check that the spinner is silver and the wheels are exposed. The CAP equipment remains fitted with other paint selections. Only N429CP automatically hides wheel fairings.
2. Load the simulated aircraft and check total weight. The mission edition adds an estimated 12 lb at the model reference CG and changes fuselage drag coefficient from 0.155 to 0.156. Both are provisional. The belly array is illustrative. Avoid adding the same equipment twice.
3. With the simulator running and engine off, open Plugins → RAP - XP12 → Preflight and maintenance. Review service items. The accumulated condition log stays with this aircraft.
4. Start using the vendor checklist or the simulator's quick start. Turn on avionics, wait for both displays and acknowledge the MFD startup prompt. Check avionics health, source and active navdata. A powered display does not confirm an active procedure.
5. For a mission check the [observer guide](Observer/README.md), receiver status, frequency and active scenario. The example C-1 file is provided separately from the exercise server. Loading a grid does not start the transmitter.

## G1000 SAR option

The existing G1000 SAR extension and XPPython3 are separate prerequisites. Run the shared grid installer in this build even if you installed the earlier grid update. It adds the 206 activation check. Use the installer button **Enable 206 in installed G1000 SAR** with the aircraft selected. It adds the aircraft filename to the global extension allowlist and keeps other aircraft, mission and activation preferences. This applies to every aircraft with that filename. The separate Disable button reverses that shared setting. Restore does not silently change the settings of other aircraft.

Bind g1000_sar/toggle in X-Plane. Toggle the page on the powered MFD. LOAD reads Resources/plugins/PythonPlugins/g1000_sar_mission.json. SAVE replaces that shared mission. For the demo, back up the existing mission before substituting CAP-VSAR/ESCON-grid.json. The demo uses four corners around ESCON and 1 NM spacing. Six points define three tracks. The example grid ID is a label. The separate sectional lookup example uses the larger LAX304B area. Use the FMS cursor to edit, EXPORT to save a reviewable route in Output/G1000-SAR and CLOSE to hand the MFD back. Check the simulator navdata cycle before loading an exported plan.

Viewing and exporting do not replace the navigation plan. The updated 206 permits confirmed ACTIVATE only when activation is enabled and the pilot FMS is empty. If you have a route or a procedure loaded, keep it and use preview or export. Do not attempt a mid-flight plan swap. Close the SAR page before selecting a procedure. Review source, selected leg, flight director modes and course after changing plans. Do not rely on retention of the previous approach after activation.

### Pilot-controlled search tracks

Install the [shared grid update](Optional/README.md). With an existing datum in the coverage area, use the FMS cursor to select PATTERN, choose GRID and press ENT. Without existing corners the editor suggests the quadrant containing the mission datum. An existing grid keeps its corners. Review GRID ID before starting. The outer knob positions the cursor, the inner knob changes a character and ENT commits. CLR cancels. Three letters and three digits select the full grid. Cycle the last position through blank or A–D to select a quadrant. Changing the ID recenters the mission. Changing a preview does not steer the simulator.

For ESCON enter **LAX304B**. Alternatively back up the shared mission and load Optional/ESCON-304B.json as g1000_sar_mission.json. The exercise sets LANE AXIS to HEADING, INIT DTK to 090 true and spacing to 1 NM. Check for eight tracks and GS01 through GS16. A mission with explicit corners uses them even if a grid label is present. The previous ESCON DEMO remains a custom box.

Use the map for reference while hand flying the simulator or selecting HDG for turns. Continue to the intended track endpoint before commanding the turn. Use PREV/NEXT to review endpoints and compare the recorded track with the following line. The heading bug and true course can differ. LANE AXIS controls pattern geometry only. It never engages HDG. ACTIVATE is optional and unnecessary for this workflow. Without an activated matching route, the page provides preview information. The pilot manages sequencing. GPS NAV may anticipate turns.

### Earlier custom-box test

The tested 182 extension uses the following MFD softkeys while the SAR page is open. Other builds can differ. Read the prompts before pressing a key.

| Key | Function |
| --- | --- |
| 1 / 2 | Load / save the shared mission |
| 3 | Set datum |
| 4 / 5 | Select previous / next fix |
| 6 | Mark position |
| 7 | Export the mission |
| 8 | Request activation into an empty 206 pilot FMS. A second press within five seconds confirms. The plugin checks the FMS again. |
| 10 | Change map view |
| 12 | Close and restore the native display |

For ESCON DEMO, check for GS01 through GS06, three east–west tracks, 4,500 ft planned MSL and 20.09 NM total. The tested extension limits activation to 99 entries. The grid does not engage the autopilot or set its altitude. The test used GPS as the pilot CDI source, then NAV and altitude hold. Verify the active leg on both the native MFD and SAR page. Compare the recorded track with the grid. At about 120 KIAS the simulator anticipated the turns and missed the exact corners. A sequenced route does not establish complete coverage.

The SAR extension records simulator position in Output/G1000-SAR. This is separate from the RAP guidance CSV. Back up any exercise files you want to keep before repeating a mission.

## Approach and shutdown

Use Flight guidance to compare the active and armed modes on the G1000. Record CSV before testing. For ILS check the tuned localizer and NAV source. For LPV confirm GPS sensitivity and vertical availability. Verify capture on the annunciator. An armed indication alone does not establish a coupled descent. Disconnect and reset the scenario if guidance diverges. Review the release test record for coverage.

After parking, stop the guidance recording. Switch off avionics and check that the observer display goes dark and reception stops. Follow the vendor shutdown checklist. Allow the condition log to save. Keep the original ZIP and hidden backup folders for recovery.

### Shared display compatibility

If the XPPython3 log reports a G1000 SAR texture upload failure with 0x502 and the page becomes dim, close X-Plane. With the matching extension version run `python3 sar.py repair-display "$HOME/X-Plane 12"`. This opt-in patch affects the shared extension, including the 182. It records a pre-existing OpenGL error separately and selects the texture state before uploading. Actual upload errors still trigger the original fallback. A version mismatch stops the update. To undo, use `python3 sar.py restore-display "$HOME/X-Plane 12"`. The backup stays in PythonPlugins. A prior error may originate elsewhere in the graphics stack.
