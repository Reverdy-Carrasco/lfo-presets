// lfo presets: presets for the LFOs, as the unit has them for its sounds.
//
// The unit's list of LFOs (shift + T4) and its list of sounds are one browser: rows in blue, each with a list of its own
// in ochre. The LFOs' rows come with that list empty. This pack fills it.
//
//   open     the two calls that open the list (synth, drum) hand the browser our rows (the unit's, with the presets behind
//            them) and our observer, which passes everything on to the unit's own but the pick of a preset and its deletion.
//   turn     the blue knob picks an LFO as ever; the second loads the preset under the cursor. Turned left past the
//            first preset, the second knob brings back the LFO as it was when the list opened, or as the unit gives it.
//   name     T1 and T4 are the browser's own; the write behind them goes to our files, not to the list of sounds.
//   save     T4 held: the unit's own popup and times (0.6 s, 2 s), its own names (year-day#number). The badge
//            is that of the unit's LFO OFF notice, drawn from the unit's own picture.
//
// A preset is the kind and the eight settings, as the unit writes them in a sound's file (lfo_type, lfo_params). They mean
// the same on a synth and on a drum sound: both see the same presets. Another pack's LFO joins with lfo_presets.h.
//
// Beside the pack "seq presets", which does the same for the sequencers and holds the browser's table: this pack changes
// the entries of the browser's functions instead, and passes on whatever is not its own list. Either order works.
//
// Threads. The browser's functions run on the key thread, where the unit itself puts an LFO on a sound: the settings of
// the unit's own LFOs are kept in memory and loaded there. The files, the packs' LFOs and the popup are the frame
// function's alone, on the display thread.
#include "build_r6e_card.h"
#define LFO_PRESETS_HOST
#include "lfo_presets.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" const Op1fCard op1f_card_lfo_presets OP1F_NAMED("op1f_card_lfo_presets");
static const char LOG[] = "op1f/lfo_presets.cpp";
#define CARD (&op1f_card_lfo_presets)

enum { NAME = 24, KINDS = 24, NATIVE = 6, PRESETS = 400, EACH = 99, ROWS = 32, GUESTS = 16, WORDS = 8, PLACES = 16 };

// The firmware's words.
#define W(a) (*(volatile u32*)(a))
#define B(a) (*(volatile u8*)(a))
struct FwText { u32 alloc; union { char in[16]; char* out; }; u32 length, room; };        // 28 bytes
struct FwChild { FwText name; u32 id; u32 factory; };                                    // 36 bytes
struct FwRow { FwText name; u32 id; u32 factory; u32 alloc; FwChild *begin, *end, *room; };  // 52 bytes
struct FwRows { u32 alloc; FwRow *begin, *end, *room; u32 more[4]; };
static_assert(sizeof(FwText) == 28 && sizeof(FwChild) == 36 && sizeof(FwRow) == 52, "the browser's rows");
struct Json { u32 w[4]; };

#define FN(type, address) ((type)(address))
typedef void (*V0)(); typedef u32 (*U0)(); typedef void (*VP)(void*); typedef void (*VPU)(void*, u32);
#define SIDE (W(0x84d21088u) != 0u ? 1u : 0u)                       // 0 the synth, 1 the drum
#define SLOT(side) (W((side) ? 0x11904708u : 0x11904704u) & 7u)
#define RECORD(place) (((place) & 8u ? 0x0802377cu : 0x080235dcu) + ((place) & 7u) * 0x34u)
#define KIND_OF(place) W(((place) & 8u ? 0x119035c0u : 0x119035a0u) + ((place) & 7u) * 4u)
#define BLOCK_OF(place) (((place) & 8u ? 0x11903ae0u : 0x119037e0u) + ((place) & 7u) * 32u)
#define ROW_OF(record) FN(u32 (*)(u32), 0x8d4f7ad0u)(record)          // the row a sound's list of LFOs opens on, a pack's too
#define WORDS_DOC(record, words) FN(void (*)(u32, const u32*), 0x8d4f3c84u)((record), (words))
#define ACTIVE_DOC(record, on) FN(void (*)(u32, u32), 0x8d4f3d0cu)((record), (on))
#define MODE() FN(U0, 0x8c0bcb44u)()
#define SHIFT() FN(U0, 0x8fc24ca4u)()
enum : u32 { OBSERVER = 0x08018c2cu, EDITS = 0x08018c30u, MODE_BROWSER = 8, SCREEN_FIRST = 31, SCREEN_LAST = 36 };
// The browser's controller: two knobs, a flag "a preset is chosen", and the name being edited.
enum : u32 { KNOB_ROW = 0x78, KNOB_CHILD = 0x98, CHOSEN = 0x5a, DELETING = 0x5b, EDITING = 0x4c };
#define KNOB_TOP(knob, top) FN(VPU, 0x8c0b68b0u)((void*)(knob), (top))
#define KNOB_SET(knob, to) FN(VPU, 0x8c0b6900u)((void*)(knob), (to))
#define LABELS(c, shift) FN(VPU, 0x8c0bef14u)((void*)(c), (shift))
#define BRIGHT(on) FN(void (*)(u32), 0x8c0bf408u)(on)
#define BROWSER() FN(void* (*)(), 0x8fc33000u)()
#define CURSOR(row, child) FN(void (*)(void*, u32, u32), 0x8fc31fd8u)(BROWSER(), (row), (child))
#define JSON_MAKE(j, kind) FN(VPU, 0x8c085ba8u)((j), (kind))
#define JSON_END(j) FN(VP, 0x8c0844e0u)(j)
#define JSON_HAS(j, k) FN(u32 (*)(const void*, const char*), 0x8c085068u)((j), (k))
#define JSON_AT(j, k) FN(void* (*)(void*, const char*), 0x8c085e84u)((j), (k))
#define JSON_CHARS(j) FN(const char* (*)(const void*), 0x8c084748u)(j)
#define RENAME(from, to) FN(int (*)(const char*, const char*), 0x8c051f88u)((from), (to))
#define NEW(bytes) FN(void* (*)(u32), 0x8d4e63bcu)(bytes)
#define FREE(p) FN(VP, 0x8d4e63ccu)(p)
#define SAVING(slot, left, synth) FN(void (*)(u32, u32, u32), 0x8fc635acu)((slot), (left), (synth))
#define SAVED() FN(V0, 0x8fc63588u)()
#define SAVE_FULL(slot, synth) FN(void (*)(u32, u32), 0x8fc6355cu)((slot), (synth))
#define SAVE_HIDE() FN(V0, 0x8fc6351cu)()
#define TYPE_OF_ROW(id, j) FN(int (*)(u32, const char*, u32, void*), 0x8d4f20ccu)(1, "lfo_types", (id), (j))
#define PRINT FN(int (*)(char*, u32, const char*, ...), 0x8c061d70u)
enum : u32 { OUR_SLOT = 2000, POPUP_SLOT = 0x84c9b470u };              // the popup's number for an LFO, and where the popup keeps it

static const char* const OWN[NATIVE] = { "tremolo", "value", "random", "element", "midi", "velocity" };

// The presets known. `name` is what the owner sees, `disk` the file's: the frame function brings the disk in line. A place
// is taken by its `state`, written last. BAD: a file that is no preset; its name stays taken.
enum { FREE_PLACE = 0, LIVE = 1, GONE = 2, UNREAD = 3, BAD = 4 };
struct Preset { char name[NAME], disk[NAME]; short words[WORDS]; volatile u8 state; u8 kind; };
static Preset presets[PRESETS];
static char names[KINDS][16];                                       // the LFOs met: the unit's six first, in the unit's order
static volatile u32 kinds;
static const LfoPresets* guests[GUESTS];
static volatile u32 guest_count;
static volatile u32 loaded[PLACES];                                 // the preset last loaded or saved, from 1, by the sound's place
static volatile u32 want;                                           // a pack's LFO for the frame function to load: a preset from 1, or
enum : u32 { WANT_OWN = 0x10000u };                                 // this and its kind: as it was when the list opened
static volatile u32 want_place;
static volatile u32 changes, opens;                                 // counted by the key thread

typedef u32 (*KeyFn)(u32, const u32*);
typedef void (*TurnFn)(u32, u32, int);
typedef void (*NameFn)(u32, u32, FwText*);
// The names the other sources of the pack (lfo_presets.s, the table of changes) call these by.
extern "C" {
void lfo_presets_open(const FwRows*, u32, void*, u32, u32) OP1F_NAMED("lfo_presets_open");
void lfo_presets_pick(void*, u32) OP1F_NAMED("lfo_presets_pick");
void lfo_presets_delete(void*, u32) OP1F_NAMED("lfo_presets_delete");
void lfo_presets_name(u32, u32, FwText*) OP1F_NAMED("lfo_presets_name");
u32 lfo_presets_key(u32, const u32*) OP1F_NAMED("lfo_presets_key");
u32 lfo_presets_shift_key(u32, const u32*) OP1F_NAMED("lfo_presets_shift_key");
void lfo_presets_turn(u32, u32, int) OP1F_NAMED("lfo_presets_turn");
extern const void* const lfo_presets_observer_table[] OP1F_NAMED("lfo_presets_observer_table");
extern u32 lfo_presets_real OP1F_NAMED("lfo_presets_real");              // the unit's own observer, for the functions passed on
void lfo_presets_popup(u32, u32) OP1F_NAMED("lfo_presets_popup");
// The rooms the loader fills with the instructions our jumps displace: the firmware's functions, whole.
extern const u8 lfo_presets_key_room[] OP1F_NAMED("lfo_presets_key_room");
extern const u8 lfo_presets_shift_key_room[] OP1F_NAMED("lfo_presets_shift_key_room");
extern const u8 lfo_presets_turn_room[] OP1F_NAMED("lfo_presets_turn_room");
extern const u8 lfo_presets_name_room[] OP1F_NAMED("lfo_presets_name_room");
}
u32 lfo_presets_real;

static u32 length(const char* s) { u32 n = 0; while (s[n]) ++n; return n; }
static bool same(const char* a, const char* b) { while (*a && *a == *b) { ++a; ++b; } return *a == *b; }
static bool before(const char* a, const char* b) { while (*a && *a == *b) { ++a; ++b; } return (u8)*a < (u8)*b; }
static u32 put(char* out, u32 at, u32 room, const char* s) { while (*s && at + 1 < room) out[at++] = *s++; out[at] = 0; return at; }
static void copy(void* to, const void* from, u32 bytes) { u32* a = (u32*)to; const u32* b = (const u32*)from; for (u32 n = bytes >> 2; n != 0u; --n) *a++ = *b++; }

static void begin() { if (kinds != 0u) return; for (u32 i = 0; i < (u32)NATIVE; ++i) put(names[i], 0, 16, OWN[i]); kinds = NATIVE; }
static int find_kind(const char* name) {
    for (u32 i = 0; i < kinds; ++i) if (same(names[i], name)) return (int)i;
    return -1;
}
static int add_kind(const char* name) {
    int at = find_kind(name);
    if (at >= 0 || kinds >= (u32)KINDS || length(name) > 15u || !name[0]) return at;
    put(names[kinds], 0, 16, name);
    kinds = kinds + 1;
    return (int)kinds - 1;
}
static const LfoPresets* guest_of(u32 kind) {
    for (u32 i = 0; i < guest_count; ++i) if (same(guests[i]->lfo, names[kind])) return guests[i];
    return 0;
}
static bool has_presets(u32 kind) { return kind < (u32)NATIVE || guest_of(kind) != 0; }

extern "C" int op1f_lfo_presets_join(const LfoPresets* g) OP1F_NAMED("op1f_lfo_presets_join");
extern "C" int op1f_lfo_presets_join(const LfoPresets* g) {
    if (g == 0 || g->bytes < sizeof(LfoPresets) || g->lfo == 0 || g->save == 0 || g->load == 0) return 0;
    for (u32 i = 0; i < guest_count; ++i) if (guests[i] == g) return 1;
    if (guest_count >= (u32)GUESTS) return 0;
    begin();
    int kind = add_kind(g->lfo);
    if (kind < (int)NATIVE || guest_of((u32)kind) != 0) return 0;   // one of the unit's own names, no room, or taken
    guests[guest_count] = g;
    guest_count = guest_count + 1;
    return 1;
}

// The kind a row of the list stands for, or -1.
static int kind_of_row(u32 id) {
    Json j;
    JSON_MAKE(&j, 0);
    int kind = -1;
    if (TYPE_OF_ROW(id, &j) && JSON_HAS(&j, "type")) kind = find_kind(JSON_CHARS(JSON_AT(&j, "type")));
    JSON_END(&j);
    return kind;
}

// ---- The list, on the key thread ------------------------------------------------------------------------------------

struct Observer { const void* const* table; u32 more[3]; };
static Observer observer;
static FwRows rows;
static FwRow row[ROWS];
static FwChild child[PRESETS];
static u8 row_kind[ROWS];
static u32 open_place, open_row, open_words[WORDS];                 // the sound the list is for, its LFO when the list opened
static u32 row_now;                                                 // the row the sound is on. Never asked with ROW_OF while the list is
                                                                    // open: the base takes that call for the list being opened
enum { NOT_TURNING, ROW_TURNING, CHILD_TURNING };
static u32 turning;
static int push;                                                    // the second knob's steps while no preset is chosen, or against the first

static bool ours() { return W(OBSERVER) == (u32)&observer; }
static u32 knob_at(u32 knob) { return FN(u32 (*)(u32, u32), 0x0402058cu)(W(knob + 0x10), W(knob + 0xc)); }  // the ROM's divide
static u32 row_at(u32 c) { return knob_at(c + KNOB_ROW); }
static u32 child_at(u32 c) { return knob_at(c + KNOB_CHILD); }
static u32 children(const FwRow* r) { u32 n = 0; for (const FwChild* p = r->begin; p != r->end; ++p) ++n; return n; }
static u32 rows_in(const FwRows* r) { u32 n = 0; for (const FwRow* p = r->begin; p != r->end; ++p) ++n; return n; }
static u32 preset_of(const FwChild* p) { return p->id & 0xffffu; }   // a child's id: 0x10000 and its place in `presets`

static void write_name(FwText* t, char* name) {
    u32 n = length(name);
    t->alloc = 0; t->length = n;
    if (n < 16u) { put(t->in, 0, 16, name); t->room = 15; }
    else { t->out = name; t->room = 31; }                           // the browser only reads its rows
}
static void write_child(FwChild* c, u32 preset) {
    write_name(&c->name, presets[preset].name);
    c->id = 0x10000u | preset; c->factory = 0;
}
static void sort(FwChild* from, FwChild* to) {                      // by name, as the unit's own; at most 99
    for (FwChild* i = from; i != to; ++i) {
        u32 p = preset_of(i);
        FwChild* j = i;
        while (j != from && before(presets[p].name, presets[preset_of(j - 1)].name)) { write_child(j, preset_of(j - 1)); --j; }
        write_child(j, p);
    }
}
static bool plays(u32 p) {                                         // whether the sound's settings are the preset's
    const Preset* q = &presets[p];
    if (q->kind >= (u32)NATIVE) return loaded[open_place] == p + 1u;
    if (KIND_OF(open_place) != q->kind) return false;
    for (u32 i = 0; i < (u32)WORDS; ++i) if ((short)(W(BLOCK_OF(open_place) + i * 4u) >> 16) != q->words[i]) return false;
    return true;
}
static int playing_child(u32 r) {                                   // the preset the sound plays, the one loaded last before its like
    if (row[r].id != row_now) return -1;                            // another LFO, or the unit's under a pack's
    int first = -1, n = 0;
    for (const FwChild* c = row[r].begin; c != row[r].end; ++c, ++n) if (plays(preset_of(c))) {
        if (preset_of(c) + 1u == loaded[open_place]) return n;
        if (first < 0) first = n;
    }
    return first;
}

// The rows: the unit's, and behind each the presets of its LFO. False when they do not fit ours.
static bool build(const FwRows* unit) {
    if (rows_in(unit) > (u32)ROWS || kinds == 0u) return false;
    copy(&rows, unit, sizeof rows);
    u32 n = 0;
    FwChild* free = child;
    for (const FwRow* u = unit->begin; u != unit->end; ++u, ++n) {
        FwRow* r = &row[n];
        copy(r, u, sizeof(FwRow));
        r->alloc = 0; r->begin = free; row_kind[n] = 0xff;
        int kind = kind_of_row(u->id);
        if (kind >= 0 && has_presets((u32)kind)) {
            row_kind[n] = (u8)kind;
            for (u32 p = 0; p < (u32)PRESETS; ++p)
                if (presets[p].state == LIVE && presets[p].kind == (u32)kind) { free->id = 0x10000u | p; ++free; }
            sort(r->begin, free);
        }
        r->end = r->room = free;
        r->factory = r->begin == r->end ? 1u : 0u;                  // an LFO's own name is never edited
    }
    rows.begin = row; rows.end = rows.room = row + n;
    return true;
}

typedef void (*OpenFn)(const FwRows*, u32, void*, u32, u32);
#define OPEN FN(OpenFn, 0x8c0bf94cu)
#define CONTROLLER() FN(u32 (*)(), 0x8c0be6c0u)()

// What the browser shows of the choice: bright when a preset is chosen, or where there is none to choose.
static void show(u32 c) {
    u32 r = row_at(c), n = children(&row[r]);
    CURSOR(r, child_at(c));
    BRIGHT(B(c + CHOSEN) != 0u || n == 0u ? 1u : 0u);
    W(EDITS) = B(c + CHOSEN) != 0u && n != 0u ? 2u : 4u;             // NAME and DEL only for a preset that is chosen
    LABELS(c, SHIFT());
}
static void land(u32 c) {                                           // on a row: the preset the sound plays, or none
    u32 r = row_at(c), n = children(&row[r]);
    int at = playing_child(r);
    KNOB_TOP(c + KNOB_CHILD, n != 0u ? n - 1u : 0u);
    KNOB_SET(c + KNOB_CHILD, at >= 0 ? (u32)at : 0u);
    B(c + CHOSEN) = n == 0u || at >= 0;
    push = 0;
    show(c);
}

extern "C" void lfo_presets_open(const FwRows* unit, u32 cursor, void* real, u32 mode, u32 flag) {
    if (!build(unit)) { OPEN(unit, cursor, real, mode, flag); return; }
    lfo_presets_real = (u32)real;
    copy(&observer, real, sizeof observer);                         // the controller's own words, such as the mode to go back to
    observer.table = lfo_presets_observer_table;
    u32 side = SIDE;
    open_place = side * 8u + SLOT(side);
    open_row = row_now = cursor;
    for (u32 i = 0; i < (u32)WORDS; ++i) open_words[i] = W(BLOCK_OF(open_place) + i * 4u);
    opens = opens + 1;
    turning = NOT_TURNING;
    OPEN(&rows, cursor, &observer, 2, 0);                           // 2: a list whose names are the owner's
    land(CONTROLLER());
}

// The unit's own pick of a row: the LFO with its first settings, switched on.
static void pick_row(u32 id) { row_now = id; FN(VPU, W(W(lfo_presets_real) + 0x28))((void*)lfo_presets_real, id); }
// Settings onto the sound, as after a turn on the LFO's page: its document, then what plays.
static void give(const u32* words) {
    u32 record = RECORD(open_place);
    WORDS_DOC(record, words);
    FN(VP, W(W(record) + 0x14))((void*)record);
    FN(VP, W(W(lfo_presets_real) + 0x54))((void*)lfo_presets_real);   // on, as after a pick
    ACTIVE_DOC(record, 1);
}

static void choose(u32 c) {
    u32 r = row_at(c), at = child_at(c);
    if (at >= children(&row[r])) return;
    u32 p = preset_of(row[r].begin + at);
    if (row_now != row[r].id) pick_row(row[r].id);
    loaded[open_place] = p + 1u;
    if (presets[p].kind >= (u32)NATIVE) { want_place = open_place; want = p + 1u; return; }
    u32 words[WORDS];
    for (u32 i = 0; i < (u32)WORDS; ++i) words[i] = (u32)(int)presets[p].words[i] << 16;
    give(words);
}
static void back(u32 c) {                                           // left of the first preset
    u32 r = row_at(c);
    loaded[open_place] = 0;
    want = 0;
    if (row[r].id != open_row) { pick_row(row[r].id); return; }
    if (row_kind[r] >= (u32)NATIVE) { want_place = open_place; want = WANT_OWN | row_kind[r]; return; }
    give(open_words);
}

extern "C" void lfo_presets_pick(void*, u32) {
    u32 c = CONTROLLER();
    if (turning == ROW_TURNING) { loaded[open_place] = 0; want = 0; pick_row(row[row_at(c)].id); }
    else if (turning == CHILD_TURNING) choose(c);
}

extern "C" void lfo_presets_delete(void*, u32) {
    u32 c = CONTROLLER();
    FwRow* r = &row[row_at(c)];
    u32 at = child_at(c);
    if (at >= children(r)) return;
    u32 p = preset_of(r->begin + at);
    for (FwChild* k = r->begin + at; k + 1 != r->end; ++k) write_child(k, preset_of(k + 1));
    r->end = r->end - 1;
    if (r->begin == r->end) r->factory = 1;
    for (u32 i = 0; i < (u32)PLACES; ++i) if (loaded[i] == p + 1u) loaded[i] = 0;
    if (want == p + 1u) want = 0;
    presets[p].state = GONE;
    changes = changes + 1;
    B(c + CHOSEN) = 0;
    push = 0;
}

// The browser hands a new name to the unit's list of sounds: ours goes to our own. The text is the browser's own copy.
extern "C" void lfo_presets_name(u32 synth, u32 id, FwText* text) {
    if (!ours()) { FN(NameFn, lfo_presets_name_room)(synth, id, text); return; }
    u32 c = CONTROLLER();
    FwRow* r = &row[row_at(c)];
    u32 at = child_at(c);
    if (at >= children(r)) return;
    u32 p = preset_of(r->begin + at);
    char* t = text->room >= 16u ? text->out : text->in;
    if (text->length > (u32)NAME - 1u) { text->length = NAME - 1; t[NAME - 1] = 0; }   // the browser then looks for the name we keep
    for (const FwChild* k = r->begin; k != r->end; ++k)
        if (preset_of(k) != p && same(presets[preset_of(k)].name, t)) return;             // cut to one there already
    put(presets[p].name, 0, NAME, t);
    sort(r->begin, r->end);
    changes = changes + 1;
}

extern "C" u32 lfo_presets_key(u32 c, const u32* record) {
    if (!ours()) return FN(KeyFn, lfo_presets_key_room)(c, record);
    if (record[0] == 10u || record[0] == 11u) return 1;             // lift and drop carry sounds
    u32 answer = FN(KeyFn, lfo_presets_key_room)(c, record);
    if (ours() && MODE() == MODE_BROWSER && B(c + EDITING) == 0u) show(c);
    return answer;
}
extern "C" u32 lfo_presets_shift_key(u32 c, const u32* record) {
    if (ours() && record[0] == 6u) return 1;                        // would make a folder of sounds
    return FN(KeyFn, lfo_presets_shift_key_room)(c, record);
}
extern "C" void lfo_presets_turn(u32 c, u32 knob, int turn) {
    const TurnFn unit = FN(TurnFn, lfo_presets_turn_room);
    if (!ours() || B(c + EDITING) != 0u) { unit(c, knob, turn); return; }
    if (B(c + DELETING) != 0u) FN(VPU, 0x8c0befceu)((void*)c, 0);  // a deletion not confirmed was for the preset left now
    u32 r = row_at(c);
    if (knob == 0u) {
        turning = ROW_TURNING;
        unit(c, knob, turn);
        turning = NOT_TURNING;
        if (row_at(c) != r) land(c);
        return;
    }
    u32 n = children(&row[r]);
    if (n == 0u) return;
    int steps = (int)(short)turn >> 10;
    if (B(c + CHOSEN) == 0u) {                                      // none chosen yet: a row's worth of steps takes the first
        push = push + steps < 0 ? 0 : push + steps;
        if (push < 4) return;
        push = 0;
        KNOB_SET(c + KNOB_CHILD, child_at(c));
        B(c + CHOSEN) = 1;
        choose(c);
        show(c);
    } else if (steps < 0 && W(c + KNOB_CHILD + 0x10) == 0u) {       // against the first: back to the sound's own
        push -= steps;
        if (push < 4) return;
        push = 0;
        B(c + CHOSEN) = 0;
        back(c);
        show(c);
    } else {
        push = 0;
        turning = CHILD_TURNING;
        unit(c, knob, turn);
        turning = NOT_TURNING;
    }
}

// ---- The files and the key held, on the display thread --------------------------------------------------------------

static u32 file_name(char* out, u32 kind, const char* name) {
    u32 at = put(out, 0, 64, names[kind]);
    at = put(out, at, 64, "/");
    at = put(out, at, 64, name);
    return put(out, at, 64, kind < (u32)NATIVE ? ".json" : ".bin");
}
static bool path_of(char* out, u32 room, u32 kind, const char* name) {
    char file[64];
    file_name(file, kind, name);
    return op1f_path(CARD, 0, file, out, room) >= 0;
}

// A pack's LFO as it was when the list opened, kept for the way back.
static struct { u32 kind, size; void* bytes; } own;
static u32 opens_seen, changes_seen;
static void keep_own() {
    if (own.bytes != 0) FREE(own.bytes);
    own.bytes = 0;
    u32 kind = 0xff;
    for (u32 r = 0; r < rows_in(&rows); ++r) if (row[r].id == open_row) kind = row_kind[r];
    if (kind >= kinds || kind < (u32)NATIVE) return;
    const LfoPresets* g = guest_of(kind);
    u32* room = (u32*)op1f_memory(CARD, 0);
    if (g == 0 || room == 0) return;
    int got = g->save(open_place, room, LFO_PRESETS_ROOM);
    if (got <= 0 || got > (int)LFO_PRESETS_ROOM) return;
    void* bytes = NEW(((u32)got + 3u) & ~3u);
    if (bytes == 0) return;
    copy(bytes, room, ((u32)got + 3u) & ~3u);
    own.kind = kind; own.size = (u32)got; own.bytes = bytes;
}
static void load_guest(u32 w, u32 place) {
    if (w & WANT_OWN) {
        const LfoPresets* g = guest_of(w & 0xffu);
        if (g != 0 && own.bytes != 0 && own.kind == (w & 0xffu)) g->load(place, own.bytes, own.size);
        return;
    }
    const Preset* p = &presets[w - 1u];
    if (p->state != LIVE) return;
    const LfoPresets* g = guest_of(p->kind);
    void* room = op1f_memory(CARD, 0);
    char file[64];
    file_name(file, p->kind, p->disk);
    int got = g != 0 && room != 0 ? op1f_read(CARD, 0, file, room, LFO_PRESETS_ROOM) : 0;
    bool done = got > 0 && g->load(place, room, (u32)got) != 0;
    op1f_log(done ? 3 : 2, LOG, __LINE__, "%s '%s' for place %i: %s", names[p->kind], p->disk, place, done ? "loaded" : "not loaded");
}

// One of the unit's own LFOs read from its file, by our own reader: the unit's stops the machine at a value of another
// type than asked. False for anything else than a whole preset of that kind.
static const char* blank(const char* s) { while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r') ++s; return s; }
static const char* after(const char* s, const char* what) {         // behind the text, or 0 when it does not begin with it
    while (*what) if (*s++ != *what++) return 0;
    return s;
}
static const char* member(const char* s, const char* key) {         // the value of a member, or 0
    for (; *s; ++s) if (*s == '"') {
        const char* v = after(s + 1, key);
        if (v != 0 && *v == '"') { v = blank(v + 1); if (*v == ':') return blank(v + 1); }
    }
    return 0;
}
static bool read_words(u32 kind, const char* name, short* words) {
    char file[64], text[1024];
    file_name(file, kind, name);
    int got = op1f_read(CARD, 0, file, text, sizeof text - 1u);
    if (got <= 0 || got >= (int)sizeof text) return false;
    text[got] = 0;
    const char* s = member(text, "lfo_type");
    if (s == 0 || *s != '"') return false;
    s = after(s + 1, names[kind]);
    if (s == 0 || *s != '"') return false;
    s = member(text, "lfo_params");
    if (s == 0 || *s != '[') return false;
    for (u32 i = 0; i < (u32)WORDS; ++i) {
        s = blank(s + 1);
        bool less = *s == '-';
        if (less) ++s;
        if (*s < '0' || *s > '9') return false;
        int v = 0;
        for (; *s >= '0' && *s <= '9'; ++s) if (v < 100000) v = v * 10 + (*s - '0');
        if (v > 32767) v = less ? 32768 : 32767;
        words[i] = (short)(less ? -v : v);
        s = blank(s);
        if (*s != (i + 1u < (u32)WORDS ? ',' : ']')) return false;
    }
    return true;
}

// A free place and a free name for a new preset, or -1. The names are the unit's for a sound it saves: year-day#number.
static int new_place(u32 kind, char* name) {
    const int* now = FN(const int* (*)(), 0x8fca82a8u)();
    int place = -1;
    u32 many = 0;
    for (u32 p = 0; p < (u32)PRESETS; ++p) {
        if (presets[p].state == FREE_PLACE) { if (place < 0) place = (int)p; }
        else if (presets[p].kind == kind) ++many;
    }
    if (place < 0 || many >= (u32)EACH) return -1;
    for (int n = 1; n < 100; ++n) {
        PRINT(name, NAME, "%i-%03i#%02i", now[5] + 1900, now[7] + 1, n);
        bool taken = false;
        for (u32 p = 0; p < (u32)PRESETS && !taken; ++p)
            taken = presets[p].state != FREE_PLACE && presets[p].kind == kind && (same(presets[p].name, name) || same(presets[p].disk, name));
        if (!taken) return place;
    }
    return -1;
}
static bool save(u32 kind, u32 place, int at, const char* name) {
    char file[64];
    file_name(file, kind, name);
    Preset* p = &presets[at];
    int wrote = -1;
    if (kind < (u32)NATIVE) {
        char text[192];
        for (u32 i = 0; i < (u32)WORDS; ++i) p->words[i] = (short)(W(BLOCK_OF(place) + i * 4u) >> 16);
        const short* w = p->words;
        int n = PRINT(text, sizeof text, "{\"lfo_type\":\"%s\",\"lfo_params\":[%i,%i,%i,%i,%i,%i,%i,%i]}\n", names[kind],
                      w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7]);
        if (n > 0 && n < (int)sizeof text) wrote = op1f_write(CARD, 0, file, text, (u32)n);
    } else {
        const LfoPresets* g = guest_of(kind);
        void* room = op1f_memory(CARD, 0);
        int got = g != 0 && room != 0 ? g->save(place, room, LFO_PRESETS_ROOM) : 0;
        if (got > 0 && got <= (int)LFO_PRESETS_ROOM) wrote = op1f_write(CARD, 0, file, room, (u32)got);
    }
    if (wrote < 0) { op1f_log(2, LOG, __LINE__, "'%s' not saved (%i)", file, wrote); return false; }
    put(p->name, 0, NAME, name);
    put(p->disk, 0, NAME, name);
    p->kind = (u8)kind;
    p->state = LIVE;
    loaded[place] = (u32)at + 1u;
    op1f_log(3, LOG, __LINE__, "'%s' saved from place %i", file, place);
    return true;
}

static u32 scan_step, scan_kind, scan_place, scanned;
static char listed[EACH * OP1F_FILE_NAME];
static void scan() {                                                // the disk read at the start, a little a frame
    if (scan_step == 0u) {                                          // the sub folders: packs' LFOs too
        int got = op1f_folders(CARD, 0, listed, sizeof listed);
        if (got == OP1F_NOT_NOW) return;
        const char* s = listed;
        for (int i = 0; i < got; ++i) { add_kind(s); s += length(s) + 1u; }
        scan_step = 1;
        return;
    }
    if (scan_step == 1u) {                                          // the names, one sub folder a frame
        if (scan_kind == kinds) { scan_step = 2; return; }
        int got = op1f_list_in(CARD, 0, names[scan_kind], listed, sizeof listed);
        if (got == OP1F_NOT_NOW) return;
        const char* s = listed;
        const char* tail = scan_kind < (u32)NATIVE ? ".json" : ".bin";
        u32 place = 0;
        for (int i = 0; i < got; ++i) {
            u32 n = length(s), cut = length(tail);
            if (n > cut && n - cut < (u32)NAME && same(s + n - cut, tail)) {
                while (place < (u32)PRESETS && presets[place].state != FREE_PLACE) ++place;
                if (place == (u32)PRESETS) break;
                Preset* p = &presets[place];
                put(p->name, 0, n - cut + 1u, s);
                put(p->disk, 0, n - cut + 1u, s);
                p->kind = (u8)scan_kind;
                p->state = scan_kind < (u32)NATIVE ? UNREAD : LIVE;
            }
            s += n + 1u;
        }
        ++scan_kind;
        return;
    }
    while (scan_place < (u32)PRESETS && presets[scan_place].state != UNREAD) ++scan_place;
    if (scan_place < (u32)PRESETS) {                                // the settings, one file a frame
        Preset* p = &presets[scan_place];
        bool good = read_words(p->kind, p->disk, p->words);
        if (!good) op1f_log(2, LOG, __LINE__, "%s '%s' is no preset of this LFO: left out", names[p->kind], p->disk);
        p->state = good ? LIVE : BAD;
        return;
    }
    scanned = 1;
    u32 many = 0;
    for (u32 p = 0; p < (u32)PRESETS; ++p) if (presets[p].state == LIVE) ++many;
    op1f_log(3, LOG, __LINE__, "%i presets on the disk", many);
}

// The disk brought in line with the names: a file removed or renamed.
static void follow() {
    char from[96], to[96], file[64];
    for (u32 i = 0; i < (u32)PRESETS; ++i) {
        Preset* p = &presets[i];
        if (p->state == GONE) {
            file_name(file, p->kind, p->disk);
            int got = op1f_remove(CARD, 0, file);
            if (got == OP1F_NOT_NOW) return;
            op1f_log(3, LOG, __LINE__, "'%s' deleted", file);
            p->state = FREE_PLACE;
        } else if (p->state == LIVE && !same(p->name, p->disk)) {
            char name[NAME];
            put(name, 0, NAME, p->name);
            bool clear = true;                                      // a file still to be renamed or removed may hold that name: later, then
            for (u32 k = 0; k < (u32)PRESETS; ++k) if (k != i && presets[k].state != FREE_PLACE && presets[k].kind == p->kind && same(presets[k].disk, name)) clear = false;
            if (!clear || !path_of(from, sizeof from, p->kind, p->disk) || !path_of(to, sizeof to, p->kind, name)) { --changes_seen; continue; }
            int made = RENAME(from, to);
            op1f_log(made ? 3 : 2, LOG, __LINE__, "'%s' renamed '%s': %s", p->disk, name, made ? "done" : "failed");
            put(p->disk, 0, NAME, name);
            if (!made) put(p->name, 0, NAME, p->disk);
        }
    }
}

// T4, held. The input function counts; the frame function times and saves.
static volatile u32 presses, held, took, shown_press;               // shown_press: a press whose popup came up is a save, begun or done
static volatile u32 press_place, press_kind;
static Op1fInput pressed;
extern "C" int lfo_presets_input(const Op1fInput* e) OP1F_NAMED("lfo_presets_input");
extern "C" int lfo_presets_input(const Op1fInput* e) {
    if (e->key != 9u || e->what == (u32)OP1F_TURN) {
        if (e->what == (u32)OP1F_DOWN && e->key == 38u) held = 0;   // shift: another gesture
        return 0;
    }
    if (e->what == (u32)OP1F_DOWN) {
        held = 0;
        if (e->mode > 1u || kinds == 0u) return 0;                  // the synth's and the drum's pages alone
        u32 place = e->mode * 8u + SLOT(e->mode);
        int kind = kind_of_row(ROW_OF(RECORD(place)));
        if (kind < 0 || !has_presets((u32)kind)) return 0;          // a pack's LFO that has not joined keeps its key
        press_place = place;
        press_kind = (u32)kind;
        presses = presses + 1;
        held = 1;
        // On its own page the key switches the LFO off. That waits for the key's up, so that a save does not stop it.
        took = e->screen >= SCREEN_FIRST && e->screen <= SCREEN_LAST;
        if (took == 0u) return OP1F_SEEN;
        copy(&pressed, e, sizeof pressed);
        return 1;
    }
    if (e->what == (u32)OP1F_UP) {
        held = 0;
        if (took != 0u && shown_press != presses) op1f_key_pass(CARD, &pressed);
        took = 0;
        return 1;
    }
    return 0;
}

static u32 since, press_seen, saved_press, popup;
static void hold(const Op1fFrame* now) {
    u32 place = press_place, side = place >> 3;
    bool on = held != 0u && now->shift == 0u && now->disk == 0u && W(0x11902dacu) != 1u && now->mode == side && SLOT(side) == (place & 7u);
    if (on && press_seen != presses) { press_seen = presses; since = now->ms; popup = 0; }
    if (!on || saved_press == presses) { if (popup == 1u) { SAVE_HIDE(); popup = 0; } if (!on) since = now->ms; return; }
    u32 gone = now->ms - since;
    if (gone < 600u) return;
    if (popup == 0u && (now->screen < SCREEN_FIRST || now->screen > SCREEN_LAST)) return;   // a save is of the page the key opens
    u32 kind = press_kind;
    if (kind < (u32)NATIVE && KIND_OF(place) != kind) return;
    shown_press = presses;
    char text[NAME];
    int at = new_place(kind, text);
    if (at < 0) { SAVE_FULL(OUR_SLOT, side == 0u); popup = 1; return; }
    if (gone < 2000u) { SAVING(OUR_SLOT, 2000u - gone, side == 0u); popup = 1; return; }
    saved_press = presses;
    popup = 0;
    if (save(kind, place, at, text)) SAVED(); else SAVE_FULL(OUR_SLOT, side == 0u);
}

// The save popup drawn, by the unit itself. While it is ours, the sound's badge (its icon and number) is left out, and the
// badge of the unit's own LFO OFF notice laid there: the same box at the same place, the first part of the group "lfo" in
// lfo_popup.svg (the words are the second). Nothing of the two pictures is changed.
#define SHOWN(part) B((part) + 0x5cu)
enum : u32 { MATRIX = 0x0802fec8u, NOTICE = 0x84c9adb8u, PARTS = 0x48 };   // the screen's matrix; the notice; a group's parts: from, to
static u32 badge;                                                   // 1: another picture in its place, no badge
static void show_parts(u32 group, u8 shown) {
    if (group != 0u) for (u32 p = W(group + PARTS); p != W(group + PARTS + 4u); p += 4u) SHOWN(W(p)) = shown;
}
extern "C" void lfo_presets_popup(u32 screen, u32 time) {
    if (W(POPUP_SLOT) == OUR_SLOT && badge == 0u) {
        u32 group = W(NOTICE + 4u) != 0u ? FN(u32 (*)(u32, const char*, u32), 0x8fc25cc0u)(NOTICE, "lfo", 1) : 0u;
        badge = group != 0u && W(group + PARTS) != W(group + PARTS + 4u) ? W(W(group + PARTS)) : 1u;
    }
    bool mine = W(POPUP_SLOT) == OUR_SLOT && badge > 1u;
    if (mine) { show_parts(W(screen + 0x1cu), 0); show_parts(W(screen + 0x20u), 0); }   // the synth's, the drum's
    FN(void (*)(u32, u32), 0x8fc6396cu)(screen, time);
    if (!mine) return;
    show_parts(W(screen + 0x1cu), 1);
    show_parts(W(screen + 0x20u), 1);
    u32 how[12];                                                    // as the unit draws a picture: it (for its colours), the matrix, no offset
    how[0] = W(NOTICE + 4u);
    for (u32 i = 0; i < 9u; ++i) how[1u + i] = W(MATRIX + i * 4u);
    how[10] = how[11] = 0;
    FN(void (*)(u32, const u32*), W(W(badge) + 8u))(badge, how);
}

extern "C" void lfo_presets_frame(const Op1fFrame* now) OP1F_NAMED("lfo_presets_frame");
extern "C" void lfo_presets_frame(const Op1fFrame* now) {
    begin();
    if (!scanned) { if (now->disk == 0u) scan(); return; }
    if (now->disk == 0u && changes_seen != changes) { changes_seen = changes; follow(); }
    if (opens_seen != opens) { opens_seen = opens; keep_own(); }
    u32 w = want;
    if (w != 0u) { want = 0; load_guest(w, want_place); }
    hold(now);
}
