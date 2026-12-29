// sway: the guide's example, a small LFO of a pack (open-field, a layer with a wave) with presets in the unit's list.
// Its one value, the depth, lifts the first value of the sound's effect. See docs/for-pack-authors.md.
#include "build_r6e_card.h"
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

extern "C" void sway_frame(const Op1fFrame*) OP1F_NAMED("sway_frame");
extern "C" void sway_frame(const Op1fFrame*) {
    static int joined;
    if (!joined) { joined = 1; lfo_presets_join(&my_presets); }
}

extern "C" void sway_wave(Op1fWaveBlock* now) OP1F_NAMED("sway_wave");
extern "C" void sway_wave(Op1fWaveBlock* now) {
    if (now->effect_count > 0u) now->effect_values[0] += (int)depth[now->place & 15u] * 32;
}
