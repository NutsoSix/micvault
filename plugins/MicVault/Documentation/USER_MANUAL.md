# MicVault User Manual

**Version 2.1.0**

MicVault is a virtual microphone system for your DAW. It places a locker of
64 studio and 64 stage microphones, voiced one by one — condensers, dynamics,
ribbons, references, stage vocal and stage instrument mics — at the front
of your signal chain, and lets you reposition, re-aim, and correct them as if
you had moved the physical mic.

## Installation

### VST3
Run the Windows installer and follow the prompts. The VST3 is installed to
the system VST3 folder (`C:\Program Files\Common Files\VST3`) and appears in
your DAW's plugin list after a rescan.

### Standalone
Choose the "Standalone Application" component during installation. A shortcut
is placed on the Desktop and Start Menu. The standalone app takes audio from
your default audio input device.

## The Interface

### Mic Locker (left panel)
Browse all 128 microphones (and Reference Direct) grouped by family. Click a model to load it. The row
highlights amber when active. Use the family chips (ALL / LC / SC / DM / RM /
SR / SV / SI) at the top to filter the list.

| Family | Models | Character |
|--------|--------|-----------|
| LC | 29 | Large-diaphragm condensers: German, Austrian, Danish, Japanese and boutique tube and FET classics |
| SC | 12 | Small-diaphragm condensers: tube pencils, classical standards, precision omnis, a shotgun |
| DM | 11 | Dynamics: broadcast, kick, tom, amp, hypercardioid studio types |
| RM | 10 | Ribbons: Hollywood, BBC and modern, passive and with a tube |
| SR | 2 + 1 | Measurement references, and Reference Direct (no microphone) |
| SV | 32 | Stage vocal: handheld dynamics and condensers, a ribbon, headsets, lavaliers |
| SI | 32 | Stage instrument: kick, snare, tom, overhead, amp, clip-on, boundary |

There are no budget microphones in the locker. The names are our own. Each mic
is a voicing in the style of a type of professional microphone, built from its
published character; it is not a measurement of one unit, and no maker is
connected with MicVault.

### Polar Pattern (center)
The radar shows the live polar response of the current pattern. The dashed
grey ghost is the model's native capsule; the solid amber trace is your
current setting; when off-axis correction is engaged a second dashed trace
shows the correction target.

- **PATTERN** — sweeps continuously from omni (0%) through cardioid (50%)
  to figure-8 (100%).
- **AXIS** — rotates the mic off-axis in degrees (0–180°). Rear-lobe
  coloration and polarity flips are modeled as you rotate.

### Voicing (right panel)
- **NATIVE** — sets PATTERN to the selected microphone's own pattern (a ribbon
  is a figure-8, a precision omni is an omni).
- **COLOR** — the electronics behind the capsule: tube (2nd harmonic),
  transformer (3rd harmonic, low end first) or both, as the microphone has it.
  0% is clean, 50% is the default, 100% is a hot signal. Clean microphones have
  little or none.
- **PHASE** — turns the polarity over.
- **PROX EQ** — blends the proximity (bass-tilt) effect in close.
- **LOW CUT** — steps through the model's own high-pass stages (OFF/1/2/3). A
  microphone without a low cut of its own gets 80, 50 and 30 Hz.
- **PAD** — attenuates up to 12 dB. On selected vintage models the pad also
  shifts the tone, exactly like the physical originals.
- **OUTPUT** — output trim, ±24 dB.
- **MIX** — dry/wet blend; use 50% to parallel a modeled mic against the raw
  source, or 0% to keep only the unprocessed signal.

### Off-Axis Correction (bottom row)
Real microphones color sound arriving off-axis. MicVault measures that
coloration and can correct it.

- **IN** — engages the 12-band off-axis correction engine.
- **AUTO** — disables correction below 1 kHz (protects the low end; also
  disables the distance controls while engaged).
- **REV** — reverses the model's front/back orientation before correction.
- **PATTERN** — the target polar response to correct toward.
- **ON DIST / OFF DIST** — working distance and expected off-axis distance;
  these scale the correction depth.

### Preset Chips
VOCALS, DRUMS, VOICE-OVER, GUITAR and STAGE load curated starting points
(model, pattern, distances and correction settings).

### Output Meter
Two-bar meter showing post-processing output level per channel.

### Resizing
Drag the corner grip (bottom right) to resize continuously, aspect-locked.
The chosen size is remembered.

## Signal Path

`Input → on-axis voicing → proximity → angle coloration → off-axis correction →
capsule limits → pad tone shift → tube / transformer → low cut → pad + output
gain (phase) → dry/wet mix`

Model switching is click-protected with a 5 ms crossfade.

## Tips

- For vocals: LC-01 Gold Bottle or LC-11 Tokyo 800G, PATTERN 50%, ON DIST
  0.2 m, PROX EQ to taste.
- For voice-over: DM-02 Ballad Classic with LOW CUT stage 1, close up
  (0.15 m).
- For drum overheads: RM-01 BBC Overhead with correction IN, OFF DIST around
  2 m.
- For a live voice: SV-01 Chicago Ball, very close (0.1 m), LOW CUT 1. NATIVE gives
  the supercardioid mics their own, tighter pattern.
- For guitar: DM-08 Amp Classic '80s, very close (0.1 m).
- Use the SR family as a transparent "reference" to A/B what the voicing is
  doing: SR-03 Reference Direct bypasses all voicing but keeps pattern,
  axis and proximity controls.

## Credits

Built with Audio Plugin Coder (APC) by Noizefield and JUCE 9. License: AGPLv3.

**© 2026 NutsoSix** — https://github.com/NutsoSix
