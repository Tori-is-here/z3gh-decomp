#include "m2c_prelude.h"

typedef struct Key {
    s16 angles[4];
    f32 value;
} Key;

typedef struct Step {
    f32 time;
    f32 value;
} Step;

typedef struct Motion {
    u8 unknown_00[4];
    s8 count;
    s8 key_count;
    s8 step_count;
    u8 unknown_07;
    Key *keys;
    Step *steps;
    u8 unknown_10[0x50];
} Motion;

typedef struct Scale {
    f32 base;
    f32 ratio;
} Scale;

extern Motion D_00400210[];
extern f32 D_00420660[];
extern Scale D_00453D40[][0x6A];
extern Scale *D_00453B90[];
extern Scale **D_00427F68;
extern s32 D_00469C60[7];
extern void initialize_shared_render_vector_state(void);

static inline void clear_motions(void)
{
    Motion *motion = D_00400210;
    Key *keys;
    Step *steps;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 0x6A; i++, motion++) {
        keys = motion->keys;
        count = motion->count * motion->key_count;
        for (j = 0; j < count; j++)
            keys++->value = 0.0f;
        steps = motion->steps;
        count = motion->count * motion->step_count;
        for (j = 0; j < count; j++)
            steps++->value = 0.0f;
    }
}

static inline void set_scales(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 0x6A; i++) {
        f32 height = D_00420660[i];
        Scale *scales = D_00453D40[i];

        for (j = 0; j < 0x6A; j++) {
            scales[j].ratio = height / D_00420660[j];
            scales[j].base = 1.0f;
        }
        D_00453B90[i] = scales;
    }
}

/* Clears the scale values of all motions and builds a table of height ratios between the characters. */
void initialize_character_motion_scale_tables(void)
{
    s32 i;

    clear_motions();
    set_scales();
    D_00427F68 = D_00453B90;
    for (i = 0; i < 7; i++)
        D_00469C60[i] = 1;
    initialize_shared_render_vector_state();
}
