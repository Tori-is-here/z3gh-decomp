#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Params { s32 other; s32 part; s32 kind; s32 number; s32 side; } Params;
typedef struct Effect { f32 *position; f32 *direction; s8 unknown_08[0x24]; } Effect;
typedef struct Model { u8 unknown_000[0x650]; f32 parts[3][4]; } Model;
typedef struct Battle { u8 unknown_0000[0x8974]; Model *characters[2]; } Battle;
extern Battle *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void (*D_004212A0[])(Effect *);
extern f32 normalize_vector3_in_place(void *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void func_0013C030(f32);
extern void func_0013BF10(f32);
extern void *memset(void *, s32, u32);
static inline void copy_vector(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(dst)
    }
}
static inline f32 to_radians(s16 angle)
{
    return 3.1415927f * angle / 32768.0f;
}
static inline void start_effect(s32 kind, Effect effect)
{
    if (kind >= 0 && kind <= 0x10)
        D_004212A0[kind](&effect);
}
s32 func_0021A0D0(void *task, u8 *record)
{
    Params *params = *(Params **)(record + 0x2C);
    s32 other = params->other;
    s32 part = params->part;
    s32 kind = params->kind;
    s32 number = params->number;
    s32 side = params->side;
    u8 *model = (u8 *)(number * 0x680 + (s32)g_render_data_base->characters[side]);
    u8 *character = *(u8 **)(model + 0xBB8);
    u8 *parts = model + 0x650;
    Effect effect;
    f32 position[4];
    f32 direction[4];
    f32 angle;

    if (other != -1) {
        copy_vector(parts + part * 0x10, position);
        vu_subtract(direction, parts + part * 0x10, *(u8 **)(character + 0x1354) + other * 0x10 + 0x650);
        normalize_vector3_in_place(direction);
    } else {
        copy_vector(parts + part * 0x10, position);
        push_vu_register_state(g_mode_vu_render_state_context_003A7000);
        func_0013C030(to_radians(*(s16 *)(character + 0x17A4)));
        angle = *(s16 *)(character + 0x17A8);
        func_0013BF10(3.1415927f * angle / 32768.0f);
        direction[0] = 0.0f;
        direction[1] = 0.0f;
        direction[2] = 1.0f;
        direction[3] = 1.0f;
        vu_transform_direction(direction, direction);
        pop_vu_register_states(1);
    }
    memset(&effect, 0, sizeof(effect));
    effect.position = position;
    effect.direction = direction;
    start_effect(kind, effect);
    return 1;
}
