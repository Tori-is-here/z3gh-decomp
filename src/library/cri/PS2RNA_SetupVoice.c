#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D4;
extern s32 D_003D08D8;
extern s32 D_003D08F8;
extern s32 D_003D08FC;
extern const char D_0041BE00[];
extern const char D_0041BE30[];
extern const char D_0041BE60[];

void format_deci2_debug_output(const char *, ...);

void PS2RNA_SetupVoice(s32 arg0, s32 arg1)
{
    s32 count;
    s32 size;
    s32 *p;

    if (arg0 < 0) {
        format_deci2_debug_output(D_0041BE00, arg0);
        return;
    }
    if (arg1 < 0) {
        format_deci2_debug_output(D_0041BE30, arg1);
        return;
    }
    count = arg0 * 2 + arg1;
    size = count * 65;
    if (count > 32) {
        format_deci2_debug_output(D_0041BE60, 32);
        return;
    }
    p = &D_003D08D0;
    D_003D08F8 = arg0;
    D_003D08FC = arg1;
    D_003D08D4 = size << 8;
    D_003D08D8 = 1;
    D_003D08D0 = count;
}
