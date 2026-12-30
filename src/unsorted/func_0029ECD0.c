#include "m2c_prelude.h"

void func_002967D0(void *);
extern u8 *volatile D_0055ECC4[];
extern s32 D_0055ED04[];

void func_0029ECD0(int arg0)
{
    u8 *p = D_0055ECC4[0];
    s32 *var_s1;
    s32 i;
    if (arg0 == *((s8 *)(p + 0x11E0))) {
        return;
    }
    i = 0;
    D_0055ED04[0] |= 1;
    *((s8 *)(p + 0x11E0)) = arg0;
    p = D_0055ECC4[0];
    var_s1 = (s32 *)(p + 0x80);
    do {
        func_002967D0(var_s1);
        i++;
        *var_s1 = -1;
        var_s1 += 0x10;
    } while (i < 0x40);
}
