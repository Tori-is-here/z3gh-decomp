#include "common.h"

void sceSifSetRpcQueue(void *, s32);
s32 GetThreadId(void);
void sceSifRegisterRpc(void *, u32, s32, void *, s32, void *, void *);
void *func_00166C90(u32, void *, u32);
void sceSifRpcLoop(void *);

extern u32 D_003C8624;
extern volatile s32 D_003C8628;
extern s32 D_003C8EE8;
extern s32 D_003C8F30;
extern s32 D_003C8F50;

s32 func_00166D40(void)
{
    sceSifSetRpcQueue(&D_003C8F30, GetThreadId());
    sceSifRegisterRpc(&D_003C8EE8, D_003C8624, func_00166C90, &D_003C8F50, 0, 0, &D_003C8F30);
    D_003C8628 = 1;
    sceSifRpcLoop(&D_003C8F30);
    return 0;
}
