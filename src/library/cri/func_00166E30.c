#include "common.h"

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

extern s32 D_003C8EC0;
extern s32 D_00436E40;
extern s32 D_00436F40;

void func_00166E30(s32 arg0)
{
    D_00436E40 = arg0;
    sceSifCallRpc(&D_003C8EC0, 3U, 0U, &D_00436E40, 4, &D_00436F40, 0, NULL, NULL);
}
