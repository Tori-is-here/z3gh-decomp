#include "common.h"

s32 func_00150180(void *, u8 *, s32);
s32 func_00150230(u8 *);
s32 func_00150738(u8 *);
s32 func_001508B0(void *, u8 *, s32);
s32 func_00151020(u8 *);
s32 func_00151188(void *, u8 *, s32);
s32 func_00151CB0(void *, u8 *, s32);
s32 func_00152E40(void *, u8 *, s32);
s32 func_001530B0(u8 *);
s32 func_00153308(void *, u8 *, s32);
s32 func_001538B8(u8 *);

s32 func_00152048(void *arg0, u8 *arg1, u32 arg2)
{
    u16 id = *(u16 *)arg1;

    id = (id << 8) | (id >> 8);
    if (id == 0x8000)
        return func_00151CB0(arg0, arg1, arg2);
    if (func_001530B0(arg1))
        return func_00152E40(arg0, arg1, arg2);
    if (func_001538B8(arg1))
        return func_00153308(arg0, arg1, arg2);
    if (func_00150738(arg1))
        return func_001508B0(arg0, arg1, arg2);
    if (func_00151020(arg1))
        return func_00151188(arg0, arg1, arg2);
    if (func_00150230(arg1))
        return func_00150180(arg0, arg1, arg2);
    return -1;
}
