// lfo_presets.h: presets for your own LFO, in the unit's list of LFOs.
//
// For a pack that adds an LFO (open-field, base 35, a layer). Copy this file into your pack: no permission to ask, no
// credit needed, no build dependency (0BSD: use, change and share it freely). The pack "lfo presets" shows presets
// beside the unit's own LFOs: hold T4 to save, shift + T4 to load, rename and delete. With this file, your LFO gets the
// same, drawn and stored for you. Until you join, T4 on a sound that rides your LFO is left to your pack.
//
// Nothing to do when "lfo presets" is not on the unit: the name below is optional, your pack runs as before.
//
//   static int my_save(unsigned place, void* out, unsigned room) { ...; return bytes; }     // 0 or less: nothing to save
//   static int my_load(unsigned place, const void* data, unsigned bytes) { ...; return 1; } // 0: not a preset of yours
//   static const LfoPresets presets = { sizeof(LfoPresets), "my-lfo", my_save, my_load };
//
//   // once, from your frame function:
//   if (!joined) { joined = 1; lfo_presets_join(&presets); }
//
// The whole guide, with an example: https://github.com/Reverdy-Carrasco/lfo-presets/blob/main/docs/for-pack-authors.md
//
// The rules
//   - `lfo` is the name in your LFO's ask (recipe.json), not its label.
//   - `place` is the sound's: 0 to 7 a synth slot, 8 to 15 a drum slot. All of them see the same presets.
//   - The sound already rides your LFO when `load` is called: set your own values there, nothing else.
//   - Both functions are called on the display thread, one at a time, never inside your own frame function. Your wave
//     and key functions may run meanwhile: share single words, or use op1f_mask.
//   - `save` must change nothing: it is also called when the list opens, to keep the current settings. Those bytes may
//     go back to `load`.
//   - A preset is your bytes, as you wrote them, 4,096 at most. Begin with a version number of your own, so that a
//     later version of your pack can read the presets of an earlier one.
//   - `load` gets exactly what `save` gave. The buffer is not yours once you come back: copy what you keep.
//   - The table and its name stay in place while the unit runs (constant data).
#ifndef LFO_PRESETS_H
#define LFO_PRESETS_H

struct LfoPresets {
    unsigned bytes;                                                       // sizeof(LfoPresets)
    const char* lfo;                                                      // your LFO's name, 1 to 15 characters
    int (*save)(unsigned place, void* out, unsigned room);                 // the bytes written, 0 or less for none
    int (*load)(unsigned place, const void* data, unsigned bytes);         // not 0 when it was taken
};
enum { LFO_PRESETS_ROOM = 4096 };

#ifndef LFO_PRESETS_HOST
extern "C" int op1f_lfo_presets_join(const LfoPresets*) asm("op1f_lfo_presets_join") __attribute__((weak));

// Not 0 when "lfo presets" is on the unit and took your LFO.
static inline int lfo_presets_join(const LfoPresets* mine) {
    return &op1f_lfo_presets_join != 0 ? op1f_lfo_presets_join(mine) : 0;
}
#endif
#endif
