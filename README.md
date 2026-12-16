# InfiniTime – Bridge edition

A personal fork of [InfiniTime](https://github.com/InfiniTimeOrg/InfiniTime) for the
[PineTime](https://pine64.org/devices/pinetime/) with a German user interface and a
sci-fi control panel look, inspired by the bridge consoles of classic space series.

![Screenshots: Bridge watch face, app menu, quick settings, settings, navigation](doc/fork/screens.png)

## What's different

- **Bridge watch face**: time, date, battery, Bluetooth, weather and steps in a rounded console frame.
  Fonts are built in, no resource package needed.
- **Console theme**: app menu, quick settings and settings list as colored pills inside a frame
  with an elbow and side bar.
- **Condensed UI font**: [Antonio](https://github.com/googlefonts/antonioFont) replaces JetBrains Mono
  as the default font, including German umlauts.
- **German texts**: settings, apps, weather conditions, weekday and month names.
- **Navigation**: distance in large digits, instruction text with the street name, display stays on,
  vibration 200 m and 30 m before a turn and at the destination.
- **Trimmed default build**: watch faces Digital and Bridge; Paint, Paddle, Metronome and Alarm removed.
- **Fix**: opening the watch face setting no longer crashes when the enabled watch faces skip enum values.

More watch faces are in the code but not in the default build: `WordClock` (German), `Rings`,
`Binary` and `Flip` (split-flap clock). Add them with `ENABLE_WATCHFACES`, for example
`-DENABLE_WATCHFACES="WatchFace::Digital, WatchFace::Bridge, WatchFace::Flip"`.

## Build

Same as upstream, see [Build and program](doc/buildAndProgram.md). The DFU package for over-the-air
updates is built with `-DBUILD_DFU=1` as `pinetime-mcuboot-app-dfu-<version>.zip`.

## Install

1. On the watch: *Einstellungen → Funk-Update → Bis Neustart* (or *Settings → Over-the-air → Till reboot*
   on stock InfiniTime).
2. Open the DFU zip with [Gadgetbridge](https://gadgetbridge.org/) and install it.
3. After the reboot: *Einstellungen → Firmware → Bestätigen*, otherwise the watch rolls back on the next reboot.
4. Pick the watch face under *Einstellungen → Zifferblatt*.

Weather and navigation come from the phone through Gadgetbridge (for example with Breezy Weather and OsmAnd).

## Branches

- `theme-star-trek`: everything above
- `feature/new-watchfaces`: watch faces, navigation and the crash fix, without the theme

## License

GPL-3.0, like [InfiniTime](https://github.com/InfiniTimeOrg/InfiniTime). The Antonio font is licensed under
the [SIL Open Font License 1.1](src/displayapp/fonts/Antonio-OFL.txt).
