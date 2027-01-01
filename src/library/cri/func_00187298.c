#include "common.h"

u32 *sceDmaGetChan(s32);
s32 func_00101F90(u32 *, s32, s32);

void func_00187298(s32 arg0, s32 *arg1) { *arg1 = func_00101F90(sceDmaGetChan(arg0), 1, 0x1E); }
