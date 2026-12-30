#include "m2c_prelude.h"

extern u8 D_00409A00[];

void *func_00244EF0(s32 arg0, s32 arg1) {
    return (u8 *)&D_00409A00 + (arg0 * 0x28) + (arg1 * 5);
}
