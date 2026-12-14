# Sectional grid lookup for G1000 SAR

This local build of G1000 SAR 0.1.0 includes the grid lookup, source, Apache 2.0 license, NOTICE and checksums. The build records local changes in BUILD.json. The four display and plugin modules in the workstation installation differ from the base package. The shared installer updates the recognized plugin.py with a 206-only check. Existing display and renderer customizations stay in place.

Close X-Plane before installation. For an existing G1000 SAR installation, select the aircraft in Install-RAP and choose **Update shared CAP grids and 206 FMS protection**. The command-line equivalent from the unpacked RAP folder is `python3 sar.py grids "$HOME/X-Plane 12"`. The installer checks the original mission, editor, table and plugin files before updating them and backs them up in PythonPlugins/.rap-grids-original. It refuses unknown local edits. Use `python3 sar.py restore-grids "$HOME/X-Plane 12"` to roll back the entire grid integration, including the 206 check. The command needs the original backups. Avoid activating over an existing plan with earlier builds. The aircraft restore button is independent.

For a new installation with XPPython3 working, extract g1000-sar-0.1.0-grids.zip at the X-Plane root. Do not extract over a customized installation. Select **Enable 206 in installed G1000 SAR** to allow the Stationair. The installer preserves existing activation preferences.

See OPERATIONS.md for knob entry, pilot-controlled turns and the ESCON-304B.json example. The nested archive contains G1000-SAR/docs/SOURCES.md with the table edition, coverage and exceptions. For simulator use only.
