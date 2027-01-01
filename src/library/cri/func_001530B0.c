#include "common.h"

s32 memcmp(const void *, const void *, u32);

extern s32 D_00417AA8;

s32 func_001530B0(void *arg0) { return memcmp(arg0, &D_00417AA8, 4U) == 0; }
