#include "m2c_prelude.h"

extern s32 strncmp_001287D8(const void *, const char *, u32);
extern s32 set_pseudorandom_state(s32);
extern s32 advance_pseudorandom_state(s32);
typedef struct Block { u8 name[0xC]; s32 seed; u8 sums[0x10]; u8 data[0x10]; } Block;
static inline u8 decode(u8 value, u8 key)
{
    u8 random = advance_pseudorandom_state((key & 0xF) + 8);
    return value + key - random;
}
static inline s32 is_zero(u8 value)
{
    s32 used = value != 0;
    return !used;
}
s32 func_001F2300(Block *block, s32 size)
{
    s32 count;
    s32 i;
    u8 *data;
    s32 seed;
    u8 key;

    if (strncmp_001287D8(block, "#SPF 1.0", 8) != 0)
        return 1;
    count = size - 0x20;
    data = block->data;
    i = 0;
    while (count--) {
        block->sums[i] -= *data++;
        i = (i + 1) & 0xF;
    }
    for (i = 0; i < 16; i++) {
        if (!is_zero(block->sums[i]))
            return 2;
    }
    seed = set_pseudorandom_state(block->seed);
    advance_pseudorandom_state(0x20);
    data = block->data;
    key = 0;
    count = 0x10;
    while (count--) {
        key = *data = decode(*data, key);
        data++;
    }
    count = size - 0x30;
    i = 0;
    while (count--) {
        key = *data = decode(*data, key);
        data++;
        block->data[i] -= key;
        i = (i + 1) & 0xF;
    }
    for (i = 0; i < 16; i++) {
        if (!is_zero(block->data[i]))
            return 3;
    }
    set_pseudorandom_state(seed);
    return 0;
}
