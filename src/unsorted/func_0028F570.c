#include "m2c_prelude.h"

s32 func_0031F3C0();
extern u32 D_004283D8;
extern s32 D_004283EC;
extern void func_0028F380();

void func_0028F570(u8 *arg0)
{
    M2C_UNK *var_v1;
    if (((u32 *)(&D_004283D8))[D_004283EC] & 0x8000) {
        D_004283EC ^= 1;
        return;
    }
    if (func_0031F3C0(D_004283EC, 0, 0) != 0) {
        D_004283EC ^= 1;
    } else {
        if (&func_0028F380 == ((void *)0)) {
            var_v1 = (void *)0;
        } else {
            var_v1 = &func_0028F380;
        }
        *((M2C_UNK **)(((s8 *)arg0) + 0x1C)) = var_v1;
    }
}
