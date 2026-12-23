# Changelog — MicVault

## 2.1.0 — 2026-12-23

- **64 stage microphones** next to the 64 studio ones, 128 in all: SV-01 to SV-32
  for voices (handheld dynamics and condensers, a ribbon, headsets, lavaliers) and
  SI-01 to SI-32 for instruments (kick, snare, toms, overheads, amps, clip-ons,
  boundary plates). No budget mics.
- **New:** SV and SI filters above the locker, and a STAGE starting point.
- The studio mics are unchanged and sessions load the same mic. Automation written
  for the microphone selector in 2.0 or earlier needs to be drawn again, because
  the list is longer.

## 2.0.0 — 2026-12-22

- **64 studio microphones** (was 36), no budget mics: 29 new ones, and DM-01 and
  LC-17 are now studio types (Berlin Hyper, Vienna ULS). Reference Direct stays
  as the 65th entry. Sessions from 1.0 load the same slot; the two replaced mics
  sound different. Automation written for the microphone selector in 1.0 needs
  to be drawn again, because the list is longer.
- **Fixed:** PATTERN, AXIS, ON DIST, OFF DIST, PROX EQ, PAD and the correction
  PATTERN did nothing after the plugin had started. They work, and move without
  clicks.
- **Fixed:** LOW CUT raised the lows by about 40 dB instead of cutting them. It is
  a real low cut now. Turn LOW CUT off in 1.0 sessions if you had lowered the
  level to live with it.
- **New:** COLOR, the tube and transformer of the selected mic. Sessions from 1.0
  load with COLOR at 0.
- **New:** NATIVE sets the pattern the microphone itself has. PHASE has a button.
- **Fixed:** AUTO, REV and the VOCALS / DRUMS / VOICE-OVER / GUITAR buttons were
  never connected and did nothing.
- **Fixed:** REV turns the pattern around: a reversed figure-8 has the opposite
  polarity, and the chart no longer runs off its edge.
- **Fixed:** the page was missing part of its styles, the knob pointers and the
  output meter did not follow.
- **Publisher is NutsoSix.** Plugin IDs are unchanged. License: AGPLv3.

## 1.0.0 — 2026-11-17

Initial release.

- 36 original microphone models across five families
  (LC × 18, SC × 2, DM × 8, RM × 5, SR × 3)
- Continuous polar-pattern morphing (omni → cardioid → figure-8) with live
  radar visualization and native-pattern ghost trace
- Axis rotation (0–180°) with rear-lobe coloration and polarity modeling
- Proximity effect with per-model signatures and Prox EQ blend
- 12-band off-axis correction engine with AUTO (sub-1 kHz protect) and
  front/back reversal
- Multi-stage per-model low-cut, tone-shifting pad (vintage models),
  ±24 dB output trim, dry/wet mix, phase invert
- Click-protected 5 ms model-switch crossfade
- Four one-click source presets (vocals, drums, voice-over, guitar)
- Resizable WebView2 UI (Amber Signal theme), aspect-locked corner grip
- Formats: VST3 + Standalone (Windows)
