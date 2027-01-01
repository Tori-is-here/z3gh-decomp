#include "common.h"

extern s32 D_003C7DD4;
extern volatile s32 D_003C7DEC;
extern s8 D_003C7D98[];

s32 func_00166078(void);
void format_deci2_debug_output(const char *, ...);

extern const char D_0041A618[];
extern const char D_0041A628[];
extern const char D_0041A648[];
extern const char D_0041A668[];
extern const char D_0041A688[];
extern const char D_0041A6A8[];
extern const char D_0041A6C8[];

s32 func_001660C8(void)
{
    format_deci2_debug_output(D_0041A618);
    format_deci2_debug_output(D_0041A628, D_003C7DD4);
    format_deci2_debug_output(D_0041A648, D_003C7DEC);
    format_deci2_debug_output(D_0041A668, D_003C7D98[2]);
    if (D_003C7D98[1] == 1)
        format_deci2_debug_output(D_0041A688);
    if (D_003C7D98[1] == 2)
        format_deci2_debug_output(D_0041A6A8);
    format_deci2_debug_output(D_0041A6C8, func_00166078());
    return 0;
}
