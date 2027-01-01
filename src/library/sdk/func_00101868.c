#include "common.h"

void format_deci2_debug_output(const char *, ...);
void func_00102000(volatile s32 *);

extern const char D_00414388[];

void func_00101868(volatile s32 *arg0)
{
    s32 count = 0x1000000;

    while (*arg0 & 0x100)
        if (--count < 0) {
            format_deci2_debug_output(D_00414388);
            func_00102000(arg0);
        }
}
