#include "m2c_prelude.h"

extern s64 D_004C6F00[2];

s64 func_001F32D0(s32 arg0)
{
    return D_004C6F00[0] & ((s64)1) << arg0;
}
