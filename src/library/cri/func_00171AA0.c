#include "common.h"

void func_001713C0(void);
void func_001713D8(void);

extern s32 D_00439470;

void func_00171AA0(s32 arg0, s32 arg1)
{
    func_001713C0();
    (*(s32 *)((u8 *)&D_00439470)) = arg0;
    (*(s32 *)((u8 *)&D_00439470 + 4)) = arg1;
    func_001713D8();
}
