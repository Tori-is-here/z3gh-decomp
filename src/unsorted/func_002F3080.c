#include "m2c_prelude.h"

void func_002F3080(u8 *base, s16 index)
{
    s8 *entry = (s8 *)base + index * 12;
    *(s8 *)(base + 0xBA4) = entry[0x258];
    *(s8 *)(base + 0xBA5) = entry[0x259];
    *(s8 *)(base + 0xBA6) = entry[0x25A];
    *(s8 *)(base + 0xBA7) = entry[0x25B];
    *(s8 *)(base + 0xBA8) = entry[0x25C];
    *(s8 *)(base + 0xBA9) = entry[0x25D];
    *(s8 *)(base + 0xBAA) = entry[0x25E];
    *(s8 *)(base + 0xBAB) = entry[0x25F];
    *(s32 *)(base + 0xBAC) = *(s32 *)(entry + 0x260);
}
