# Give your LFO presets

You wrote an LFO for open-field ([a layer](https://github.com/LaP0573/open-field/blob/main/docs/layers.md#an-lfo-layer)). With one file and two short functions, it gets presets like the unit's own. You don't need to ask us, to be listed here, or to credit anyone.

![SWAY, an LFO from another pack, in the list with its three presets](images/other-pack.png)

*SWAY, the example of this guide.*

| Done for you | Yours to write |
|---|---|
| The hold on `T4`, the popup, the list, renaming, deleting, the files | One function that gives your data, one that takes it back |

If lfo presets is not on the unit, nothing changes: your pack runs as before.

**Your LFO already uses a hold on `T4`?** Until you join, that key stays yours. Once you join, holding it saves a preset.

## 1. Copy the file

Copy [`lfo_presets.h`](../examples/lfo-presets/lfo_presets.h) next to your sources. Its licence is 0BSD: use it, change it and share it freely, with no notice to keep.

Your `recipe.json` stays the same. Don't add `lfo presets` to `works_with`: the link is optional and made when the unit starts.

## 2. Write the two functions, and join

Here is an example, for an LFO with one value. The whole pack is in [`examples/sway`](../examples/sway).

```cpp
#include "lfo_presets.h"

static unsigned depth[16];                                              // what the LFO plays, by the sound's place

struct Preset { unsigned version, depth; };

static int my_save(unsigned place, void* out, unsigned room) {
    if (place > 15u || room < sizeof(Preset)) return 0;
    Preset* p = (Preset*)out;
    p->version = 1;
    p->depth = depth[place];
    return sizeof(Preset);                                              // the bytes written; 0 or less: nothing to save
}

static int my_load(unsigned place, const void* data, unsigned bytes) {
    const Preset* p = (const Preset*)data;
    if (place > 15u || bytes != sizeof(Preset) || p->version != 1u) return 0;   // not a preset of ours
    if (p->depth > 100u) return 0;
    depth[place] = p->depth;                                            // one word: the wave may run at any moment
    return 1;                                                           // taken
}

static const LfoPresets my_presets = { sizeof(LfoPresets), "sway", my_save, my_load };
```

Then, at the top of your card's frame function:

```cpp
static int joined;
if (!joined) { joined = 1; lfo_presets_join(&my_presets); }
```

That's all. Replace `sway` with the `name` of your LFO's ask in `recipe.json` (not its label).

## 3. Try it

1. Put `base.pack`, `lfo presets.pack` and your pack on the unit, or in the [op1emu](https://github.com/atticusmas/op1emu) emulator.
2. Choose your LFO and hold `T4` for two seconds: the popup says SAVED.
3. Change your settings, then press `SHIFT` + `T4`. The preset you just saved is highlighted: turn the ochre knob left. Your changed settings are still there.
4. Turn it right: the saved settings come back. Turn it left again: your changed settings return.

If this doesn't work, check that `lfo_presets_join` returns 1. It returns 0 when lfo presets is absent, when the table is incomplete, when the name is one of the unit's own or already joined, or when 16 LFOs have joined.

## The rules

- **`place`** is the sound's: 0 to 7 for the synth slots, 8 to 15 for the drum slots. All of them see the same presets.
- **The sound already rides your LFO** when `load` is called. Set your own values there, nothing else.
- **Thread.** Both functions run on the display thread, one at a time, never inside your own frame function. Your wave and key functions can run meanwhile: share single words, or use `op1f_mask` for a short time.
- **`save` must change nothing.** It is also called when the list opens, to keep the current settings. Those bytes may then go back to `load`.
- **`load` can be called often**, once for each preset the knob passes, and while the sound plays.
- **Check before you change anything.** Files can be damaged or come from another version. Return 0 and leave your settings as they were.
- **The buffer is not yours** after you return. It starts on a 32-byte boundary. Copy what you keep.
- **Size:** 4,096 bytes at most for a preset.
- **Keep reading your old versions.** Start with a version number, so later releases can still open earlier presets.
- **Keep your LFO's name.** The presets are filed under it: a new name starts with an empty list.
- `my_presets` and its name stay in place while the unit runs: make them constant.

## Where presets go

`user/pf/lfo-presets/<name>/`, one `.bin` file each, holding exactly the bytes you gave. The limits are 99 presets for each LFO, and 400 in all.
