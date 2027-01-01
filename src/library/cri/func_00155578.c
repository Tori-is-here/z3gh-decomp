#include "common.h"

void func_00171AA0();
extern s32 D_003B8800;
extern s32 D_003B8804;

void func_00155578(s32 arg0, s32 arg1)
{
    D_003B8800 = arg0;
    D_003B8804 = arg1;
    func_00171AA0();
}
