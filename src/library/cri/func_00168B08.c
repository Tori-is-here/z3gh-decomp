#include "common.h"

extern const char D_0041AD60[];
extern const char D_0041AD68[];
extern s32 D_003C9F58;
extern s32 D_003C9F40[];

s32 strcmp_00128290(const char *, const char *);
void format_deci2_debug_output(const char *, ...);
s32 func_001689D8(const char *);
s32 func_00168A18(const char *, s32 *, s32 *);
void func_001688E8(s32 *, const char *, s32, s32);

s32 func_00168B08(const char *arg0, s32 *arg1)
{
    if (strcmp_00128290(D_0041AD60, arg0) == 0) {
        arg1[0] = 0;
        arg1[1] = -1;
        if (D_003C9F58 != 2)
            format_deci2_debug_output(D_0041AD68, 46);
        return 1;
    }
    if (func_001689D8(arg0) == 1) {
        s32 sector;
        s32 count;
        func_00168A18(arg0, &sector, &count);
        arg1[0] = sector;
        arg1[1] = count * 2048;
        return 0;
    }
    arg1[0] = 0;
    arg1[1] = 0;
    if (D_003C9F40[0] != 0)
        func_001688E8(arg1, arg0, D_003C9F40[0], D_003C9F40[1]);
    return 0;
}
