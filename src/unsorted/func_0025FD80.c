#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *func_0020FD20(s32);
extern f32 normalize_vector3_in_place(void *);
extern void func_0024E040(void *, void *, u8 *, s32, f32);
void func_0025FD80(u8 *effect)
{
    u8 *motion = func_0020FD20(*(s32 *)effect);
    u8 *setup = *(u8 **)(effect + 0x18);

    switch (*(s16 *)(setup + 0x58)) {
    case 0:
        break;
    case 1:
        vu_copy(motion + 0x20, setup + 0x30);
        normalize_vector3_in_place(motion + 0x20);
        break;
    case 2: {
        u8 *character = *(u8 **)(effect + 8);
        vu_subtract(motion + 0x20, *(u8 **)(character + 0x1354) + 0x650, character + 0x650);
        normalize_vector3_in_place(motion + 0x20);
        break;
    }
    case 3:
        func_0024E040(motion + 0x20, motion, *(u8 **)(effect + 8), 1, 30.0f);
        normalize_vector3_in_place(motion + 0x20);
        break;
    }
}
