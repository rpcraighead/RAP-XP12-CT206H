# Mission observer

The two audio panels align across the MFD, each with a 17.2 mm gap. The ELT, its switch target and the Hobbs meter move 52 mm right. The new devices are separate surfaces in the 3D cockpit. Use the right seat to see the lower controls past the yoke.

## Built-in cockpit

Select **CAP Mission • built-in observer**. The simulation requires avionics power and at least 10 V on bus 1. No Air Manager window or X11 bridge is needed.

- Click the six receiver buttons to monitor X-Plane copilot COM, NAV, ADF and DME audio. A green selection shows the simulator switch state. Headset routing depends on the simulator setup.
- The direction finder needs the separately installed CAP-VSAR XPPython3 engine and an active exercise. The receiver starts at 121.500 MHz. FREQ switches between simulated 121.500 and 121.600. Use PWR, VOL buttons or the wheel over the DF. The swept audio cue follows receiver opening and signal level. It is synthesized locally. The bearing is clockwise from the simulated nose. A held bearing can survive a brief loss of audio. NO BEARING means no valid direction. DF OFFLINE indicates an unavailable provider.
- PWR and PREV/NEXT operate two local training memories. The built-in FM display does not transmit, receive network voice, change an external radio, or replicate the full TDFM keypad.
- Use this mode with the external MO controls closed. Two panels writing receiver state can conflict. The full Air Manager layout is a different installer choice.

## Linked cockpit

Select **CAP Mission • optional Air Manager bridge** for the existing CAP-VSAR Air Manager 4.2 MO Station (RT-600) panel. Keep it visible at 1920 × 1080 in the standard layout under X11. The bridge uses XComposite on that named window, shares a temporary image under the user's runtime directory, and forwards button and wheel events to the instrument areas. The assistant process starts when the aircraft loads. It does not transmit over the network.

Air Manager owns the breakers, mission master and DF inputs. Use the wheel on knobs and click keys. The GMA, mission radio and RT-600 mirror the station. When the stream is unavailable the simplified view can show receiver status but does not take over the external DF power, frequency or audio. Install built-in mode for independent operation. Verify receiver and audio state after changing modes.
