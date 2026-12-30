#include "m2c_prelude.h"

typedef struct Names { u8 unknown_000[0xF20]; s8 order[2]; } Names;
typedef struct Block { u8 bytes[100]; } Block;
extern u8 *D_00427A04;
extern void *memcpy(void *, const void *, u32);
static inline u8 *first_entry(u8 *base, s32 index)
{
    return index == -1 ? 0 : base + index * 0x1E0 + 0x110;
}
void func_0021E7F0(s32 a, s32 b)
{
    u8 saved[100];
    u8 *base = D_00427A04;
    s32 first = ((s8 *)(base + 0xF20))[a];
    u8 *from = first_entry(base, first);
    s8 *other = &((s8 *)(base + 0xF20))[b];
    u8 *to = first_entry(base, *other);

    memcpy(saved, from + 0x4C, 100);
    memcpy(from + 0x4C, to + 0x4C, 100);
    memcpy(to + 0x4C, saved, 100);
    from = D_00427A04 + first * 0x1E0 + 0x8A0;
    to = D_00427A04 + *other * 0x1E0 + 0x8A0;
    memcpy(saved, from + 0x4C, 100);
    memcpy(from + 0x4C, to + 0x4C, 100);
    memcpy(to + 0x4C, saved, 100);
    ((s8 *)(base + 0xF20))[a] = *other;
    *other = first;
}
