#include "m2c_prelude.h"

s32 func_00296E40(const char *, s32);
extern u8 *volatile D_0055ECC4[];

void func_0029EC80(const char *name, s32 value)
{
    u32 index = func_00296E40(name, value);
    if (index != (u32)-1) {
        /* This is the original 32-bit EE address calculation. */
        u32 scene = (u32)D_0055ECC4[0];
        *(s32 *)((u8 *)((index << 2) + scene) + 0x1080) = value;
    }
}
