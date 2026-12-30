#include "m2c_prelude.h"

s64 func_00282AF0();
extern void func_00314840();

void func_003147D0(void *arg0)
{
    u8 *w = ((u8 *)arg0) + 0x30;
    if (((s8)func_00282AF0(*((s32 *)(((u8 *)arg0) + 0x30)))) == 4) {
        (*((u8 **)(w + 8)))[w[0xD] + 0x11] = 0;
        *((void **)(((u8 *)arg0) + 0x1C)) = (func_00314840 == 0) ? (0) : (func_00314840);
    }
}
