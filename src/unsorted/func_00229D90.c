#include "m2c_prelude.h"

s32 * func_0021EC40();

extern u8 *func_0021EC70(s32);
void func_00229D90(void *arg0)
{
    s32 *flags;
    u8 *data;
    flags = func_0021EC40(*((s32 *)arg0));
    data = func_0021EC70(*((s32 *)arg0));
    if (*((s32 *)(((u8 *)arg0) + 4)) == 0) {
        *flags &= ~0x20000;
        if (*((f32 *)(data + 0xF4)) == 0.0f) {
            flags[2] = 0;
        }
    } else {
        *flags |= 0x20000;
    }
}
