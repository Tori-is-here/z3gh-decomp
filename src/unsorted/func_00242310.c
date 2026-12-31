#include "m2c_prelude.h"

typedef struct Slot {
    s32 flags;
    u8 unknown_04[0x30];
    f32 step, count;
} Slot;

typedef struct Player {
    u8 unknown_00[0x10];
    s32 energy, maximum;
} Player;

typedef struct Source {
    u8 unknown_00[0x1C];
    void **timelines;
} Source;

typedef struct Globals {
    u8 unknown_0000[0x1110];
    void *textures;
    Source *source;
} Globals;

typedef struct Gauge {
    void *record;
    f32 levels[7];
    s32 is_empty[7];
    u8 unknown_3C[0x28];
} Gauge;

typedef struct Panel {
    u8 unknown_000[0x220];
    Gauge gauges[4];
} Panel;

extern Globals *D_00427A04;
extern Panel D_00541CE0;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern f32 D_00428304;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 func_0021EA20(s32);
extern void func_0021EA50(s32);
extern void func_0021EA70(s32);
extern Slot *func_0021EC40(s32);
extern Player *func_0021EC70(s32);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_00242310(s32 side)
{
    Globals *globals = D_00427A04;
    s32 number = func_0021EA20(side);
    Player *player = func_0021EC70(number);
    Slot *slot;
    s32 current;
    s32 maximum;
    s32 i;

    func_0021EA70(number);
    slot = func_0021EC40(number);
    func_0021EA50(number);
    use_textures(globals->textures, 0x04010000);
    current = player->energy / 1000;
    maximum = player->maximum / 1000;
    for (i = 0; i < 7; i++) {
        D_00541CE0.gauges[side].is_empty[i] = i >= maximum ? 1 : 0;
        D_00541CE0.gauges[side].levels[i] = 1000.0f;
        if (i == current)
            D_00541CE0.gauges[side].levels[i] = player->energy % 1000;
        if (i > current)
            D_00541CE0.gauges[side].levels[i] = 0.0f;
    }
    if (slot->flags & 0x200)
        D_00541CE0.gauges[side].levels[player->energy / 1000 - 1] += slot->step;
    if (slot->flags & 0x400) {
        push_render_state_record(NULL);
        load_default_render_state_record(NULL);
        build_render_record_from_timeline(globals->source->timelines[side + 42],
                                          D_00541CE0.gauges[side].record, slot->step);
        pop_render_state_record();
    }
    if (player->energy < 1000)
        slot->count += D_00428304;
}
