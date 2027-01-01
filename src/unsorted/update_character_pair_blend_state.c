#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Fighter {
    u8 unknown_0000[0xCB4];
    s16 mode;
    u8 unknown_0CB6[0x69A];
    s32 side;
    u8 unknown_1354[0x6E0];
    s16 unknown_1A34;
    s16 unknown_1A36;
    s16 presses;
} Fighter;

typedef struct Request {
    Fighter *fighter;
    s32 kind;
} Request;

/* Places in the battle's data, which is too large and too little known for a struct here. */
#define ROUTES 0x5C4
#define FIRST_FIGHTER 0x8974
#define SECOND_FIGHTER 0x8978
#define CLASH_STATE 0x8AF9

#define FIGHTER_AT(offset) (*(Fighter **)(render + (offset)))
#define STATE (*(s8 *)(render + CLASH_STATE))

extern u8 *g_render_data_base;
extern void func_0024B710(s32, Request);
extern void func_0024B6E0(void *);
extern void func_0022AA80(s32, s32 *);
extern void func_001EA470(s32, s32, u32, s32 *, f32, f32);
extern void begin_character_audio_resource_transition(void *, s32, s32, s32);
extern void func_0024B6C0(void *, f32);
extern void set_character_audio_resource_gain(f32, void *);

/* Finds the point that lies t of the way from a to b. */
static inline void vu_blend(f32 t, void *b, void *a, void *dst)
{
    s32 bits;

    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 bits, t
        nop
        qmtc2.ni bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline s32 clamp(s32 x)
{
    return x > 100 ? 100 : (x < -100 ? -100 : x);
}

static inline f32 absolute(f32 x)
{
    return x < 0.0f ? -x : x;
}

static inline f32 minimum(f32 b, f32 a)
{
    return a < b ? a : b;
}

static inline void *get_route(Fighter *fighter, u8 *render)
{
    return ROUTES + render + 0x20 * (3 + fighter->side);
}

static inline void reset_presses(s32 fighter, u8 *render)
{
    FIGHTER_AT(fighter)->unknown_1A36 = 0;
    FIGHTER_AT(fighter)->presses = 0;
    FIGHTER_AT(fighter)->unknown_1A34 = 0;
}

/* Runs the contest in which two fighters press buttons against each other. The first step
 * sets both of them up. After that, the difference in presses moves the effect between them. */
s32 update_character_pair_blend_state(void *a, void *b)
{
    f32 blend;
    u8 *render = g_render_data_base;

    if (!STATE)
        return 0;
    switch (STATE) {
    case 1: {
        Vector middle;
        s32 effect[4];
        Request request;
        s32 first = FIRST_FIGHTER;

        FIGHTER_AT(first)->mode = 2;
        FIGHTER_AT(SECOND_FIGHTER)->mode = 2;
        request.kind = 3;
        request.fighter = FIGHTER_AT(first);
        func_0024B710(-1, request);
        request.fighter = FIGHTER_AT(SECOND_FIGHTER);
        func_0024B710(-1, request);
        vu_blend(0.5f, b, a, &middle);
        func_0024B6E0(&middle);
        effect[0] = -1;
        func_0022AA80(0x2F, effect);
        reset_presses(first, render);
        reset_presses(SECOND_FIGHTER, render);
        func_001EA470(1, 0x24, 0, 0, 0.0f, 1.0f);
        begin_character_audio_resource_transition(get_route(FIGHTER_AT(first), render), 0x6B, 0, -1);
        STATE = 2;
    }
    case 2:
        /* The extra brackets are needed for the match. */
        blend = ((((f32)(100 +
                         clamp(FIGHTER_AT(FIRST_FIGHTER)->presses - FIGHTER_AT(SECOND_FIGHTER)->presses))))) /
                200.0f;
        func_0024B6C0(FIGHTER_AT(FIRST_FIGHTER), blend);
        func_0024B6C0(FIGHTER_AT(SECOND_FIGHTER), 1.0f - blend);
        blend = minimum(1.0f, 0.2f + 2.0f * absolute(blend - 0.5f));
        set_character_audio_resource_gain(blend * 0.3f + 0.7f,
                                          ROUTES + render + (FIGHTER_AT(FIRST_FIGHTER)->side + 3) * 0x20);
        break;
    }
    return 1;
}
