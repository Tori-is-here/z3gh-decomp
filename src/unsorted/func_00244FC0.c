#include "m2c_prelude.h"

extern M2C_UNK D_00408FD0[];

void func_00244FC0(s32 arg0, s32 arg1) {
    ((M2C_UNK (*)())(*(s32 *)((u8 *)D_00408FD0 + (arg1 * 4))))();
}
