#include "common.h"

extern s32 D_003C9F58;
extern const char D_0041AD20[];
extern const char D_0041AD38[];
extern const char D_0041AD48[];

s64 func_00129FD8(const char *, char **, s32);
void format_deci2_debug_output(const char *, ...);

s32 func_00168A18(const char *arg0, s32 *arg1, s32 *arg2)
{
    char *end = (char *)arg0;

    *arg1 = func_00129FD8(arg0, &end, 16);
    if (*end != 0)
        end++;
    if (arg2 != NULL)
        *arg2 = func_00129FD8(end, &end, 16);
    if (D_003C9F58 == 0)
        format_deci2_debug_output(D_0041AD20, arg0);
    if (D_003C9F58 == 0)
        format_deci2_debug_output(D_0041AD38, *arg1);
    if (D_003C9F58 == 0)
        format_deci2_debug_output(D_0041AD48, *arg2);
    return 1;
}
