# Vibe Mini

<!--
  This README is the project's page in Creator Lab. Resona Lab uploads it with every
  release, so write it for players, not developers (developer notes go in DEVELOPING.md).
  Keep it current: when controls or behaviour change, update "How to use it" and "Controls".
  Images: put them in images/ and add a Markdown image link to a relative path such as images/screen.png.
  Comments like this one are not shown on the page.
-->

A Uni-Vibe-style chorus for the Resona Box: the liquid, throbbing swirl of the late-'60s
Shin-ei Uni-Vibe, the sound of Hendrix at Woodstock and of Robin Trower's "Bridge of Sighs".

It works the way the original does. One oscillator pulses a small incandescent bulb, and four
photocells watching that bulb move four phase-shift stages, each tuned by its own capacitor
(15 nF, 220 nF, 470 pF and 4.7 nF, the original's values). The bulb heats quickly and cools
slowly, and the photocells react quickly to light and recover slowly in the dark. Together they
give the sweep its lopsided, heartbeat-like pulse, which gets rounder and gentler at high speed,
just as a real lamp does. The four stages are not perfect all-pass filters, as on the original:
each one boosts the highs a little more than the lows, so the tone breathes with the sweep.

## Vibe Mini or Vibe LX?

Both are modulation effects for the Resona Box, and they are easy to mix up. They model two
different machines.

| | Vibe LX | Vibe Mini |
| --- | --- | --- |
| Models | A rotary (Leslie-style) speaker cabinet | A Shin-ei Uni-Vibe pedal |
| How it moves the sound | A turning horn and bass drum: Doppler pitch shift, loudness swing and a moving tone filter | A lamp and four photocells sweeping four phase-shift stages, mixed with the dry signal |
| What you hear | A spinning, three-dimensional swirl with real pitch movement | A pulsing, watery throb with moving notches ("chorus" in Uni-Vibe terms) |
| Speed | Follows how hard you play, between two speeds | Set by the SPEED knob, with the lamp's own lag |
| Best for | Organ-style rotary sounds, from slow chorale to fast tremolo | The classic Uni-Vibe throb, in front of a fuzz or overdrive |

The Uni-Vibe was sold as a Leslie simulator in the '60s, but it never sounded like one: it
became famous for a sound of its own. Vibe LX is the Leslie; Vibe Mini is the Uni-Vibe.

## How to use it

1. Install it on your Resona Box and play.
2. Set **SPEED** and **INTENSITY** for the sweep, and **DEPTH** for how deep the notches cut.
3. On page 2, **BIAS** sets the lamp's resting glow, which moves the whole sweep up or down, and
   **LAMP LAG** changes how slowly the bulb responds.

Starting points:

- **Classic throb:** SPEED about 2 Hz, INTENSITY 70 %, DEPTH -2.5 dB.
- **Fast shimmer:** SPEED 4 to 5 Hz, INTENSITY 50 to 100 %.
- **Slow, deep sweep:** SPEED about 1 Hz, INTENSITY 100 %.

Like the original, it sounds best before any overdrive or fuzz.

## Controls

| Control | What it does |
| --- | --- |
| SPEED | How fast the lamp pulses, 0.3 to 12 Hz. Changes glide smoothly. |
| INTENSITY | How far the lamp swings between dim and bright: the depth of the sweep. |
| DEPTH | How deep the notches cut: the level of the phase-shifted sound against the dry sound, -6 to +3 dB. The deepest notches are around -2.5 dB. |
| VOLUME | Output level, -24 to +12 dB. |
| BIAS | The lamp's resting glow. Higher moves the whole sweep up and makes it brighter. At high INTENSITY with low BIAS the lamp goes fully dark at the bottom of each pulse. |
| LAMP LAG | How slowly the bulb heats and cools: 0.5x a quick bulb, 2x an old, lazy one (a rounder, shallower pulse at high speeds). |

On the Box, the top encoder (SELECTOR) turns to select a control and clicks to change page;
the bottom encoder (CUSTOMIZE) changes the selected control, and a long press resets it.

## Credits

These works informed this effect:

- C. Darabundit, R. Wedelich and P. Bischoff, "Digital Grey Box Model of the Uni-Vibe Effects
  Pedal", DAFx-19 (the measured photocell ranges and the phase stage's circuit model).
- R. G. Keen, "The Technology of the Univibe", geofex.com.
- The Shin-ei Uni-Vibe schematic as redrawn by J. Sproul (Wattson Classic Electronics).

Thanks to them for sharing their work. Uni-Vibe is a registered trademark of Dunlop
Manufacturing, Inc.; Vibe Mini is not affiliated with Dunlop or Shin-ei.

## Changes

- 1.0.0: First release: lamp and four-cell model, grey-box phase stages, DEPTH control.
- 0.1.0: First version.
