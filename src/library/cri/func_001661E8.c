#include "common.h"

void format_deci2_debug_output(s32 *);
extern s32 D_003C7E08;
extern s32 D_0041A6E8;

void func_001661E8(s32 arg0)
{
    D_003C7E08 = arg0;
    if (arg0 == 1) {
        format_deci2_debug_output(&D_0041A6E8);
    }
}
