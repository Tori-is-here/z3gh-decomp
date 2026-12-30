#include "m2c_prelude.h"
typedef struct Script { u8 unknown_00[0x2C]; f32 *values; u8 unknown_30[0x10]; f32 result; } Script;
static inline f32 square_root(f32 value)
{
    asm volatile { sqrt.s value, value }
    return value;
}
s32 func_001CC430(void *unused, Script *script)
{
    script->result = square_root(*script->values);
    return 1;
}
