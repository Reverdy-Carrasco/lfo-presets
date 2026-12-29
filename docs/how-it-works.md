# How it works

The unit shows its LFOs and its sounds with the same browser: rows in blue, each with a list in ochre. For the LFOs, the firmware leaves the ochre list empty. This pack fills it.

It changes seven places of the firmware. The loader checks each place before changing it. Addresses are for the stock `os.ldr` 1.7.3, SHA-256 `d134eb1ac7ad88e8370d988329cd5d7419f016005b1d269034f9cf7166fad0ec`.

| Address | What the pack does there |
|---|---|
| `0x8c0d6382`, `0x8c0b7606` | Opens the list of LFOs, synth and drum: gives the browser the rows with their presets |
| `0x8c0bff14`, `0x8c0c0d28` | A key in the browser, without and with SHIFT |
| `0x8c0bf4b8` | A knob turned in the browser |
| `0x8d4ff18c` | Confirms a name: renames our file instead of a sound |
| `0x848d7898` | Draws the SAVING popup: lays the unit's own LFO badge in the place of a sound's |

Source: `lfo_presets.cpp`, `lfo_presets.s`.

- **Beside sequencer presets.** That pack holds the browser's table of functions. This one changes the start of those functions instead, and passes on every list that is not its own. No place is shared.
- **The data.** A preset is the LFO's name and its eight settings, as the firmware writes them in a sound's file (`lfo_type`, `lfo_params`).
- **Loading.** The settings of the unit's own LFOs stay in memory. They go onto the sound on the key thread, through the firmware's own functions.
- **Damaged files.** The firmware's JSON reader stops the unit when a value has an unexpected type, so the pack reads its files itself.
- **The badge** comes from the picture of the unit's own LFO OFF notice, `lfo_popup.svg`. The pack draws that one part, and changes nothing in the picture.
- **T4 held.** On an LFO's page, the pack holds the key press back and gives it to the firmware on release, unless the popup has shown.
- **An LFO of another pack** that has not joined keeps T4 to itself.
- **Threads.** The browser runs on the key thread. Files, joined LFOs and the popup belong to the display thread.
- **Other packs** join through one optional name, `op1f_lfo_presets_join`. See [the guide for pack authors](for-pack-authors.md).
