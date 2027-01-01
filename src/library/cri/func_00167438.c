#include "common.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

extern u8 D_003C8EC0[];
extern s32 D_00436E40[];
extern s32 D_00436F40[];

void func_001713C0(void);
void func_001713D8(void);

s32 func_00167438(s32 arg0, const s32 *arg1, s32 arg2, s32 *arg3, s32 arg4)
{
    s32 i;

    func_001713C0();
    for (i = 0; i < arg2; i++)
        D_00436E40[i] = arg1[i];
    sceSifCallRpc(D_003C8EC0, arg0 + 0x400, 0, D_00436E40, arg2 * 4, D_00436F40, arg4 * 4, NULL, NULL);
    for (i = 0; i < arg4; i++)
        arg3[i] = D_00436F40[i];
    func_001713D8();
    return D_00436F40[0];
}
