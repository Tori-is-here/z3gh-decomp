#include "common.h"

extern void *volatile D_003CA0E8;
extern s32 D_003CA0F8[];

void func_0016AB60(s32);
void func_0016ABF0(s32);

s32 *func_001690A8(void)
{
    D_003CA0E8;

    func_0016AB60(0);
    func_0016ABF0(0);
    return D_003CA0F8;
}
