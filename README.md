# lfo presets

An [open-field](https://github.com/LaP0573/open-field) pack for the OP-1 Field (OS 1.7.3): save, load and rename presets for every LFO, the way the unit does it for its sounds.

| Hold T4 to save | SHIFT + T4 to load |
|---|---|
| ![The unit's own popup says SAVED, with the badge of LFO OFF](docs/images/saved.png) | ![The list of LFOs in blue, with the presets of VALUE in ochre](docs/images/list.png) |

*Captured in the op1emu emulator.*

**You make an LFO for open-field?** It can have presets in this same list, with one file to copy and nobody to ask: see [the guide for pack authors](docs/for-pack-authors.md).

## Use

| To | Do this |
|---|---|
| **Save** | Hold T4 for two seconds |
| **Open the list** | SHIFT + T4 |
| **Choose an LFO** | Blue knob |
| **Load a preset** | Ochre knob: each preset loads as you reach it |
| **Get your settings back** | Ochre knob, left past the first preset |
| **Rename** | T1 |
| **Delete** | T4, then T4 again to confirm |

![Renaming a preset, with the unit's own editor](docs/images/rename.png)

- It works with ELEMENT, MIDI, RANDOM, TREMOLO, VALUE and VELOCITY.
- Synth and drum sounds share the same presets.
- The list opens on the preset the sound is playing, after a restart too.
- A new preset is named after the date, like the unit's sounds: year, day of the year, number.

**Your settings are kept only while the list is open.** If you moved to another LFO, turning left gives that LFO's first settings instead. Save yours before you try presets if you want to keep them.

## Install

The pack was built and tested with open-field's base 88 (`base.pack`).

1. Copy [`out/lfo presets.pack`](out/lfo%20presets.pack) into `user/pk/`.
2. Restart the unit.

If the unit does not start, hold `Help` at boot to disable all packs, then delete the file.

## With other packs

- [sequencer presets](https://github.com/Reverdy-Carrasco/sequencer-presets) does the same for the sequencers. The two work together.
- UFO, from the lfo pack, keeps its own saved sets and its own hold on T4.

## State

**Version 2, 29 December 2026. Validated on a real OP-1 Field**, after tests in the [op1emu](https://github.com/atticusmas/op1emu) emulator.

Checked in the emulator:

- presets of all six LFOs load exactly as they are in their files, on synth and drum sounds;
- presets are still there after a restart, renamed or deleted ones included;
- a damaged file, or one from another LFO, is left out and the unit starts as usual;
- presets load while notes are held;
- the unit's own sounds still save as stock;
- with 17 other packs together, none is left out;
- an LFO from another pack, joined with the guide's own example.

## Limits

- 99 presets for each LFO, 400 in all.
- On an LFO's page, a short press on T4 acts when you release the key, so that holding it does not switch the LFO off.
- A preset does not keep an LFO's choice of an extra value of a pack's engine or effect.

Presets are files in `user/pf/lfo-presets/`. They stay there if you remove the pack.

## How it works

See [`docs/how-it-works.md`](docs/how-it-works.md).

## Build

In an open-field checkout with the open-xy toolchain, copy `examples/lfo-presets/` into its `examples/`, then:

```bash
python3 -I tools/table_build.py --profile examples/lfo-presets/profile.json --all
python3 -I tools/pack_build.py card \
    --recipe examples/lfo-presets/recipe.json \
    --out examples/lfo-presets/lfo_presets_card.s
python3 -I tools/pack_build.py build3 \
    --recipe examples/lfo-presets/recipe.json \
    --profile examples/lfo-presets/profile.json \
    --out "out/lfo presets.pack"
```

Built with open-field commit `f30430a` and open-xy commit `f10f6bd`.

No firmware binary is in this repository.

## License

MIT, see [LICENSE](LICENSE). By Reverdy-Carrasco, on top of [open-field](https://github.com/LaP0573/open-field). `lfo_presets.h`, the file made to be copied into other packs, is 0BSD: no credit needed.
