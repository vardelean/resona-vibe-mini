# Vibe Mini: Uni-Vibe for RESONA BOX

![Vibe Mini](dsp/images/cover.png)

A Uni-Vibe-style chorus Sound Module for the LIVTRA RESONA BOX: the pulsing, watery throb of
the late-'60s Shin-ei Uni-Vibe.

It models the original's mechanism, not just its sound. One LFO drives an incandescent lamp,
simulated as a filament that heats fast and cools slowly. Four photocells watch the lamp; each
one recovers quickly in the light and slowly in the dark, and each sets one of four
first-order phase stages with the original capacitor values (15 nF, 220 nF, 470 pF, 4.7 nF).
The stages follow the circuit analysis of an original unit, including the unequal gains of the
transistor phase splitters, which turn each all-pass into a sweeping high shelf. The output
mixes the dry and shifted signals, as in the original's Chorus mode.

Controls: Speed, Intensity, Depth, Volume, plus Bias (the lamp's resting glow) and Lamp Lag.
See [dsp/README.md](dsp/README.md) for what each one does.

## Vibe Mini and Vibe LX

[Vibe LX](https://github.com/vardelean/resona-vibe-lx) is a rotary (Leslie-style) speaker: a
turning horn and bass drum with Doppler pitch shift, loudness swing and a moving tone filter,
and speed that follows your playing. Vibe Mini is the Uni-Vibe: a lamp and photocells sweeping
phase stages, with moving notches and a heartbeat-like pulse. The Uni-Vibe was marketed as a
Leslie simulator, but the two sound quite different.

## Repository Structure

```
dsp/      Sound Module (org.vard.vibe-mini): the Uni-Vibe effect
          blocks/   the effect's own blocks: LFO, lamp, phase stage, mixer
          flow.json the signal graph (Resona Lab Flow)
LICENSE
```

## Building from Source

```sh
cd dsp
resona-lab build .
resona-lab check .
resona-lab pack build .        # -> dsp/build/org-vard-vibe-mini.rpk
```

Requires LIVTRA Creator Lab with the Resona SDK 1.0.0 (Platform API 1, RBX1 target).

## Credits

These works informed this effect:

- C. Darabundit, R. Wedelich and P. Bischoff, "Digital Grey Box Model of the Uni-Vibe Effects
  Pedal", Proc. DAFx-19, Birmingham, 2019.
- R. G. Keen, "The Technology of the Univibe":
  http://www.geofex.com/article_folders/univibe/univtech.htm
- The Shin-ei Uni-Vibe schematic, redrawn by J. Sproul (Wattson Classic Electronics, 2008).

Thanks to them for sharing their work. Uni-Vibe is a registered trademark of Dunlop
Manufacturing, Inc. This project is not affiliated with Dunlop or Shin-ei.

## License

GPL-3.0. See [LICENSE](LICENSE). Built against the Resona SDK (GPL-3.0).
