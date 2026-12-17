# RAP XP12 for the Carenado CT206H G1000 — 1.0 RC1 dual GMA preview

Fly your Carenado CT206H G1000 in X-Plane 12 with revised engine calibration, G1000 monitoring and an optional Civil Air Patrol cockpit. This free, unofficial community patch requires your own licensed copy of the **Carenado CT206H Stationair G1000 XP11 v1.0**. The original aircraft and base textures are by Carenado. This project is independent of Carenado and Civil Air Patrol.

## Architecture and release evidence

The installer patches a local copy of the licensed aircraft. The observer panel is optional; the separate V-SAR receiver and Air Manager integration are needed only for the modes that use them. This software is for simulation only.

The [release test report](DUAL-GMA-TEST.md) records a power-up control regression and its retest, a Linux simulator check, and restoration of 303 files in the Wine rollback. These are distinct from native Windows and live Air Manager acceptance tests, which remain open.

**Linux x86-64.** Tested with X-Plane 12.4.4. Requires glibc 2.38 or newer and Python 3.10 or newer. The graphical installer uses Tk. Both CAP editions also need Cairo and OpenGL.

**Windows x64 preview.** The installer and rollback passed under Wine. Native Windows X-Plane and live Air Manager tests remain open. Use a separate copy of the purchased aircraft and follow START-HERE.txt in the Windows ZIP. The repository kit targets Linux.

Both CAP editions now use the original pilot GMA 1347 faceplate for the observer. Use COM3 to listen to CAP FM, COM3 MIC to select the simulated transmit path and AUX for DF audio. See the [observer guide](kit/Observer/README.md) for the optional Air Manager update and the [test report](DUAL-GMA-TEST.md) for limitations.

Choose Standard for the aircraft upgrade, CAP Mission for a built-in observer panel, or Linked for an existing Air Manager 4.2 MO Station on X11 or Windows. CAP Mission adds the N429CP repaint, bare wheels, belly antennas, observer audio, simulated mission radio and direction finder. Live simulated beacon reception requires a separate CAP-VSAR receiver engine and an active scenario. The optional G1000 SAR extension requires XPPython3.

On Linux, download the Linux x64 preview ZIP from the release below. Close X-Plane, back up your aircraft and extract the upgrade separately. Read START-HERE.md, run `sh Install-RAP.sh`, select your CT206H folder and choose Check, Install and Verify. The installer applies changes locally. Original vendor activation is required.

**Known RC1 issues** include discrepancies in stall and runway performance and an unresolved X-Plane crash seen when replacing an approach with a search plan. Install the included SAR update if using grids. It blocks replacement of occupied plans on the 206. Use preview or export during a flight. For desktop simulation only.

## Downloads and support

- [Dual GMA preview for Linux and Windows with SHA-256 checksums](https://github.com/rpcraighead/RAP-XP12-CT206H/releases/tag/v1.0.0-rc.1-gma.1)
- [Original Linux RC1](https://github.com/rpcraighead/RAP-XP12-CT206H/releases/download/v1.0.0-rc.1/RAP-XP12-CT206H-v1.0-RC1.zip) · [SHA-256](https://github.com/rpcraighead/RAP-XP12-CT206H/releases/download/v1.0.0-rc.1/RAP-XP12-CT206H-v1.0-RC1.zip.sha256)
- [Installation](kit/START-HERE.md) · [Operating guide](kit/OPERATIONS.md) · [Simulator test results](kit/ACCEPTANCE.md)
- [Report an issue](https://github.com/rpcraighead/RAP-XP12-CT206H/issues) with your operating system, X-Plane version, RAP edition and steps to reproduce. Keep activation information, purchased aircraft files and personal details out of reports.
