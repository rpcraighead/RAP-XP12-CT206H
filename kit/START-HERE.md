# Realism Augmentation Pack – XP12 · 1.0 RC1

For the **Carenado CT206H G1000 XP11 v1.0** on Linux x86-64. Tested in X-Plane 12.4.4. This pack contains the upgrade. You supply the licensed aircraft and activate it in X-Plane. The installer never asks for an activation key.

## Install in a few steps

1. Close X-Plane and Plane Maker. Back up the aircraft. For a first install, extract the purchased aircraft under X-Plane’s Aircraft folder. Extract RAP separately, outside the aircraft folder.
2. Open a terminal in this extracted RAP folder. Run `sh Install-RAP.sh`. The launcher verifies the files before opening the installer. Python 3.10+, Tk and glibc 2.38+ are required for the desktop installer. For a shell-only installation, see [README](README.md).
3. Select the folder containing `CT206H_G1000.acf` and choose an edition below. Use **Check → Install → Verify**. Keep the hidden `.rap-1` folder. To update a previous RC1, select the same edition again.
4. Load the aircraft in X-Plane, activate with the vendor if prompted, and check **Plugins → RAP - XP12 → Avionics health**. For CAP select **Civil Air Patrol N429CP**. Confirm the MFD leaves the startup page and check observer power.
5. To revert, close the simulator, reopen the installer, select the same aircraft and choose **Restore**. Reverse shared grid changes separately using the [optional integration guide](Optional/README.md).

| Edition | Choose it for |
|---|---|
| Standard | Base RAP aircraft, maintenance and avionics monitoring |
| CAP Mission | CAP paint, gear, antennas and built-in observer. Recommended for a standalone CAP cockpit. |
| CAP linked | Existing Air Manager 4.2 MO Station on X11 at 1920 × 1080. See [observer setup](Observer/README.md). |

Both CAP editions require Cairo and OpenGL. To check the local software without selecting an aircraft, run `sh Install-RAP.sh preflight cap` or replace `cap` with `standard` or `linked`.

## Optional mission equipment

The separate CAP-VSAR receiver engine, XPPython3 and an active exercise are required for beacon reception. G1000 SAR is included under Optional as a separate install. Follow [setup](Optional/README.md) to install or upgrade and enable the 206. Existing shared installations also need the FMS protection update. Aircraft installation alone leaves shared plugins untouched.

## RC1 limits

Use the grid preview for pilot-controlled turns. With a route loaded, keep it and use preview or export. Two simulated approach-to-search transitions crashed X-Plane. The 206 protection blocks replacement of occupied plans. The underlying crash remains unresolved. Stall and runway distances still differ from handbook references. This is a simulator release candidate. See [test results](ACCEPTANCE.md) and [operating guide](OPERATIONS.md).
