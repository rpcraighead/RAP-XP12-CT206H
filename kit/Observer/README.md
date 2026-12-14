# Mission observer

The two audio panels align across the MFD, each with a 17.2 mm gap. The ELT, its switch target and the Hobbs meter move 52 mm right. The new devices are separate surfaces in the 3D cockpit. Use the right seat to see the lower controls past the yoke.

## Built-in cockpit

Select **CAP Mission • built-in observer**. The simulation requires avionics power and at least 10 V on bus 1. No Air Manager window or X11 bridge is needed.

- The installer references the buyer’s own pilot GMA 1347 geometry for the observer. Use the right-hand COM keys to listen. The left MIC keys select one transmitter and latch its monitor. A previous monitor remains on until deselected. COM1, COM2 and NAV1/2 use X-Plane’s copilot controls. The pilot panel and its original functionality remain unchanged.
- COM3 monitors the simulated CAP FM radio. COM3 MIC selects the mission transmit path. MON and MIC indicate selection only. AUX enables DF audio without changing the bearing. Check both the copilot volume using the wheel over the GMA knob and the DF volume. The simulator can start with copilot volume at zero.
- The two-second power-up check lights enabled keys. With power lost, the observer falls back to COM2. PILOT and COPLT lamps represent All, Pilot, Copilot and Crew isolation. MKR switches marker audio. The red key requests G1000 reversion. TEL, SPKR, HI SENS, manual squelch and intercom are state simulations without telephone, speaker or crew voice connections. COM 1/2, PA, ADF, DME and PLAY are inactive.
- The direction finder needs the separately installed CAP-VSAR XPPython3 engine and an active exercise. The receiver starts at 121.500 MHz. FREQ switches between simulated 121.500 and 121.600. Use PWR, VOL buttons or the wheel over the DF. The swept audio cue follows receiver opening and signal level. It is synthesized locally. The bearing is clockwise from the simulated nose. A held bearing can survive a brief loss of audio. NO BEARING means no valid direction. DF OFFLINE indicates an unavailable provider.
- PWR and PREV/NEXT operate two local training memories. The built-in FM display does not transmit, receive network voice, change an external radio, or replicate the full TDFM keypad.
- Use this mode with the external MO controls closed. Two panels writing receiver state can conflict. The full Air Manager layout is a different installer choice.

## Linked cockpit

Select **CAP Mission • optional Air Manager bridge** for the existing CAP-VSAR Air Manager 4.2 MO Station (RT-600) panel. Keep it visible at 1920 × 1080 in the standard layout under X11. The bridge uses XComposite on that named window, shares a temporary image under the user's runtime directory, and forwards button and wheel events to the instrument areas. The assistant process starts when the aircraft loads. It does not transmit over the network.

Air Manager owns the breakers, mission master and DF inputs. Use the wheel on knobs and click keys. The GMA, mission radio and RT-600 mirror the station. When the stream is unavailable the simplified view can show receiver status but does not take over the external DF power, frequency or audio. Install built-in mode for independent operation. Verify receiver and audio state after changing modes.

### Optional linked audio profile

For the supported CAP-VSAR MO Station instrument revisions, with Air Manager closed run `python Observer/airmanager.py install "<path to instruments/OPEN_DIRECTORY>"` from the kit. Substitute `restore` to undo or `check` to confirm compatibility. The helper verifies both revisions and keeps backups. Restart the station. The profile follows `rap/mo/live`. Without the helper the original external station still controls audio independently of the cockpit AUX lamp.

This simulation uses the FM position of the [CAP dual GMA requirements, sections 2.1–2.4](https://www.proulx.com/tvcs/T182T/G1000_Audio_Panel.pdf) and the [NESA mission scanner materials, slide 73](https://nesa.cap.gov/media/cms/CAP_MS_Slides__June_2024_0B9F856FF09D0.pdf#page=73). It does not implement UHF switching, rear seat swap, simultaneous PTT arbitration or a specific aircraft’s wiring. Follow the actual aircraft documentation for flight.

Read-only observer datarefs under `rap/mo/` include `com3_audio`, `com3_mic`, `aux`, `ics` (bits 1 pilot and 2 copilot), `live` (external display available) and `df_audio` (native tone playing). In linked mode the annunciators follow the captured panel, and the RT-600 owns its audio.
