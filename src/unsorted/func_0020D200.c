#include "m2c_prelude.h"

extern f32 sinf(f32), cosf(f32);
extern u32 advance_pseudorandom_state(s32);
extern f32 normalize_vector3_in_place(void *);
static inline f32 square_root(register f32 value)
{
    register f32 result;
    asm volatile { sqrt.s result, value }
    return result;
}
static inline f32 random_unit(void)
{
    return (f32)(advance_pseudorandom_state(8) & 0xFF) / 255.0f;
}
void func_0020D200(f32 *direction, f32 angle)
{
    f32 low = cosf(angle);
    f32 height = low + (1.0f - low) * (f32)(advance_pseudorandom_state(8) & 0xFF) / 255.0f;
    f32 turn = 6.2831855f * random_unit();
    f32 radius = square_root(1.0f - height * height);

    direction[0] = radius * cosf(turn);
    direction[1] = height;
    direction[2] = radius * sinf(turn);
    direction[3] = 1.0f;
    normalize_vector3_in_place(direction);
}
