#include "common.h"

extern volatile u32 D_003C7DE8;
extern s32 D_003C7DD4;
extern const char D_0041A5E8[];

void format_deci2_debug_output(const char *, ...);

void func_00165E40(void)
{
    D_003C7DE8 = 0;

    while (D_003C7DD4 == 1) {
        D_003C7DE8++;
        if (D_003C7DE8 > 0x19640000) {
            format_deci2_debug_output(D_0041A5E8);
            break;
        }
    }
}
