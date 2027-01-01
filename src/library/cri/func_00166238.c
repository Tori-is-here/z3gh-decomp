#include "common.h"

extern volatile s32 D_003C7DDC;
extern s32 D_003C7E0C;
extern const char D_0041A708[];

void format_deci2_debug_output(const char *, ...);

void func_00166238(s32 arg0)
{
    D_003C7DDC = (s8)arg0;
    D_003C7E0C = D_003C7DDC;

    if (arg0 == 1)
        format_deci2_debug_output(D_0041A708);
}
