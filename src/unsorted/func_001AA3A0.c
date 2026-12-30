#include "m2c_prelude.h"

extern u8 D_0041F820[];

void func_001AA3A0(s32 arg0, s32 arg1) {
    ((M2C_UNK (*)())(*(s32 *)(D_0041F820 + (arg0 * 4))))(arg1);
}
