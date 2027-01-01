#include "common.h"

void func_00162E48(s32, s32, s32);
void func_00162E98(s32, s16, s16, s16);

void func_00152348(void *arg0)
{
    func_00162E48((*(s32 *)((u8 *)arg0 + 8)), arg0 + 0xAC, arg0 + 0xB0);
    func_00162E98((*(s32 *)((u8 *)arg0 + 8)), (*(s16 *)((u8 *)arg0 + 0xA6)), (*(s16 *)((u8 *)arg0 + 0xA8)),
                  (*(s16 *)((u8 *)arg0 + 0xAA)));
}
