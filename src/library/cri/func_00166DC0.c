#include "common.h"

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

extern s32 D_003C8EC0;
extern s32 D_00436E40;
extern s32 D_00436F40;

s32 func_00166DC0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    (*(s32 *)((u8 *)&D_00436E40)) = arg0;
    (*(s32 *)((u8 *)&D_00436E40 + 4)) = arg1;
    (*(s32 *)((u8 *)&D_00436E40 + 8)) = arg2;
    (*(s32 *)((u8 *)&D_00436E40 + 0xC)) = arg3;
    sceSifCallRpc(&D_003C8EC0, 2, 0, &D_00436E40, 0x10, &D_00436F40, 4, 0, 0);
    return D_00436F40;
}
