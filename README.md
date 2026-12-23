# MicVault

[![CI](https://github.com/NutsoSix/micvault/actions/workflows/ci.yml/badge.svg)](https://github.com/NutsoSix/micvault/actions/workflows/ci.yml)

<img src="docs/icon.png" width="96" align="right" alt="">

**64 studio and 64 stage microphones in one plugin** (Windows, VST3 and a standalone app).
Pick a mic, then set its pattern, angle, distance, pad, low cut and the tube or
transformer behind its capsule.

![MicVault](docs/screenshot.png)

## Download

Get **MicVault-2.1.0-Windows-Setup.exe** from the
[latest release](https://github.com/NutsoSix/micvault/releases/latest). A
portable zip and the full source are on the same page, each with a `.sha256`.
Requirements: Windows 10/11 x64 and the Microsoft Edge WebView2 Runtime (built
into Windows 11). The installer is not code-signed, so Windows may show a
warning.

## What it does

- **The locker:** 29 large-diaphragm and 12 small-diaphragm condensers, 11
  dynamics, 10 ribbons and 2 measurement references for the studio; 32 vocal and 32
  instrument mics for the stage. No budget mics. Reference Direct is one more
  entry: no microphone at all.
- **PATTERN** from omni to figure-8, **NATIVE** for the mic's own pattern, **AXIS**
  and distance with proximity effect.
- **COLOR:** the mic's tube (2nd harmonic) or transformer (3rd harmonic, lows
  first), from clean to hot.
- **Off-axis correction**, LOW CUT, PAD, PHASE, MIX and five starting points.

The mics are voicings in the style of classic studio and stage microphones, built from
their published character. They are not measurements of single units. The names
are MicVault's own, and it is not affiliated with any microphone maker.

What changed since 1.0 is in [CHANGELOG.md](CHANGELOG.md); the manual is
[USER_MANUAL.md](plugins/MicVault/Documentation/USER_MANUAL.md).

## Build from source

See [BUILD.md](BUILD.md).

## License

GNU AGPLv3, see [LICENSE](LICENSE). Third-party notices are in
[THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).
