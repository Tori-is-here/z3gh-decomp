#include "m2c_prelude.h"

typedef struct Panel {
    void *node;
    void *unknown_04;
    void *first;
    void *second;
    u8 unknown_10[0x3C];
    void *third;
    void *fourth;
    u8 unknown_54[0x10];
} Panel;

typedef struct Panels {
    u8 unknown_000[0x210];
    Panel slots[2];
} Panels;

typedef struct Source {
    u8 unknown_00[0x1C];
    void **records;
} Source;

typedef struct Work {
    u8 unknown_0000[0x1110];
    u8 *textures;
    Source *source;
} Work;

typedef struct Character {
    u32 flags;
    s32 health;
    s32 maximum;
} Character;

typedef struct Gauge {
    u8 unknown_00[4];
    s32 value;
    s32 level;
    s32 unknown_0C;
    s32 left;
    s32 right;
} Gauge;

typedef struct Render {
    u8 unknown_0000[0x8918];
    s32 character_count;
} Render;

typedef struct Record {
    s32 unknown_00;
    s32 flags;
    u8 unknown_08[0x58];
} Record;

extern Work *D_00427A04;
extern Render *g_render_data_base;
extern Panels D_00541CE0[];
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_0021E7B0(u32);
extern s32 func_0021E790(u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void set_render_dispatch_mode(s32);
extern void render_record_if_active(void *);
extern s32 func_0021EA20(s32);
extern Gauge *func_0021EA70(s32);
extern Character *func_0021EA50(s32);
extern void func_0023F6C0(s32);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void func_002411A0(s32, s32, s32, s32);
extern void func_002404C0(s32, s32, s32);
extern void func_0023E9D0(s32);
extern void collect_and_render_records_for_node(void *);
extern void func_0021E130(void *, u32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_background(Work *work, s32 index)
{
    Record record;

    use_textures(work->textures, 0x4010000);
    push_render_state_record(0);
    build_render_record_from_timeline(work->source->records[index + 2], &record, 0.0f);
    pop_render_state_record();
    record.flags |= 0x18;
    render_record_if_active(&record);
}

static inline void draw_bonus(s32 i)
{
    if (func_0021E790(0x100000)) {
        Panel *panel = &D_00541CE0[0].slots[i];

        if (func_0021E7B0(0x80000000) && panel->second != 0) {
            func_0021E130(panel->second, 0x1A);
            collect_and_render_records_for_node(panel->second);
        }
    }
}

/* Draws the health and power gauges of both players. */
void func_00241550(void)
{
    s32 token;
    Work *work;
    s32 i;
    s32 j;

    if (!func_0021E7B0(1))
        return;
    work = D_00427A04;
    token = update_render_state_token_pair(2, 0x3360B);
    set_render_dispatch_mode(1);
    for (i = 0; i < g_render_data_base->character_count; i++) {
        use_textures(work->textures, 0x4010000);
        render_record_if_active(D_00541CE0[0].slots[i].node);
    }
    set_render_dispatch_mode(0);
    update_render_state_token_pair(2, token);
    for (j = 0; j < g_render_data_base->character_count; j++) {
        s32 number = func_0021EA20(j);
        Gauge *gauge = func_0021EA70(number);
        Character *character = func_0021EA50(number);

        if (character->flags & 0x1C000) {
            func_0023E9D0(j);
        } else {
            if (character->flags & 0x80)
                render_record_if_active(D_00541CE0[0].slots[j].unknown_04);
            func_0023F6C0(j);
            draw_background(work, j);
            draw_bonus(j);
            if ((character->flags & 0x800) && !(character->flags & 0x80) && gauge->level > 700)
                render_record_if_active(D_00541CE0[0].slots[j].unknown_04);
            func_002411A0(j, character->health, character->maximum, gauge->value);
            func_002404C0(j, gauge->left, gauge->right);
            render_record_if_active(D_00541CE0[0].slots[j].third);
            render_record_if_active(D_00541CE0[0].slots[j].first);
        }
        if (D_00541CE0[0].slots[j].fourth != 0)
            collect_and_render_records_for_node(D_00541CE0[0].slots[j].fourth);
    }
}
