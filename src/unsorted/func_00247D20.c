#include "m2c_prelude.h"

extern u8 *D_00427A54;
extern void func_00245470(void *);
void func_00247D20(u8 *state)
{
    u8 *row = D_00427A54 + *(s32 *)(state + 0x20) * 0x80;
    s32 angle;
    if (*(s8 *)(row + 0x39) != 0 && !(*(f32 *)(row + 0x24) < 0.43f)) {
        *(s16 *)(state + 0x30) = 0;
        angle = *(s16 *)(row + 0x34);
        *(s16 *)(state + 0x34) = 10;
        *(s16 *)(state + 0x32) = angle + 0x11;
        func_00245470(state);
    }
}
