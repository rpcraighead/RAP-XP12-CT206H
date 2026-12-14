# Dual GMA 1347 local preview, 14 December 2026

The CAP and Linked editions use the installed pilot geometry and artwork for the right instrument. The original pilot controls remain under Carenado control. See the [observer guide](kit/Observer/README.md) for references, supported switches and limitations. The routing follows the CAP program configuration with COM3 set to FM. No tail-specific wiring diagram was available.

## Verification

X-Plane 12.4.4 on Linux, isolated CT206H, built-in panel, KCRQ and the C-1 simulated ESCON beacon. The installed linked aircraft passed its 22-file check. The gauge, cockpit manipulators, observer object and binary matched the simulator test copy byte for byte.

- Selecting COM3 lit its receive lamp with the MIC selection off. COM3 MIC selected both. Returning to COM2 retained the COM3 monitor. Copilot COM2 read 7 while pilot COM1 stayed at 6. NAV1 read 1 on the copilot side and 0 on the pilot side. Selecting both isolation keys returned 3.
- After power loss the right panel selected COM2 and dropped CAP audio. The initial build lost NAV1 during bus startup. The repeat run restored NAV1, AUX and COM3 MIC after the lamp test.
- With copilot volume 0.50 and receiver volume 60, AUX on, off and on produced native FMOD tone states 1, 0 and 1. The simulated receiver and bearing each stayed valid for all three samples. Audio verification used channel state.
- A Lua harness exercised the installed Air Manager scripts with simulated callbacks for FM, AUX, disabled split, power loss and profile exit. Restore reproduced both original scripts. Restart Air Manager and check the live station before treating linked mode as flight-tested.
- The Windows x64 preview passed the Wine installer, rollback, mock bridge and 303-file restoration checks. Native Windows X-Plane testing remains open.

The original public RC1 release is unchanged.
