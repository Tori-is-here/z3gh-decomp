#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Effect { f32 *position; f32 *direction; s32 unknown_08[2]; s32 owner; s8 unknown_14[0x18]; } Effect;
typedef struct Character { u8 unknown_0000[0x650]; f32 parts[1][4]; u8 unknown_0660[0xCF0]; s32 owner; struct Character *opponent; } Character;
extern void (*D_004212A0[])(Effect *);
extern f32 normalize_vector3_in_place(void *);
extern void *memset(void *, s32, u32);
static inline void copy_vector(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(dst)
    }
}
static inline void start_effect(s32 kind, Effect effect)
{
    if (kind >= 0 && kind <= 0x10)
        D_004212A0[kind](&effect);
}
static inline void vu_midpoint(void *out, void *first, void *second)
{
    f32 half = 0.5f;
    u32 bits;

    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, half
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz acc, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}
void func_0021A2E0(s32 code, Character *character)
{
    Effect effect;
    f32 position[4];
    f32 direction[4];
    s32 part = 0;
    s32 other = -1;
    s32 is_reversed = 0;
    s32 kind;
    s32 digits;

    digits = code / 1000000;
    code %= 1000000;
    if (digits == 1)
        is_reversed = 1;
    digits = code / 10000;
    code %= 10000;
    if (digits > 0)
        other = digits - 1;
    digits = code / 100;
    kind = code % 100;
    if (digits > 0)
        part = digits - 1;
    if (other == -1) {
        copy_vector(character->parts[part], position);
        vu_subtract(direction, character->opponent->parts[0], character->parts[0]);
        if (is_reversed)
            vu_negate(direction, direction);
    } else {
        vu_midpoint(position, character->parts[part], character->opponent->parts[other]);
        vu_subtract(direction, character->opponent->parts[other], character->parts[part]);
        if (is_reversed)
            vu_negate(direction, direction);
    }
    normalize_vector3_in_place(direction);
    memset(&effect, 0, sizeof(effect));
    effect.owner = character->owner;
    effect.position = position;
    effect.direction = direction;
    start_effect(kind, effect);
}
