#include "common.h"

extern char D_003C9E10[];
extern s32 D_003C9F58;
extern const char D_0041AAA8[];
extern const char D_0041AAD8[];
extern const char D_0041AB00[];

s32 func_00168B08(const char *, s32 *);
void func_00168220(const char *, char *);
void func_001661B8(s32);
s32 func_00118B60(s32);
s32 func_00167600(s32 *, const char *);
void format_deci2_debug_output(const char *, ...);
void func_001675D0(s32, const char *);

s32 func_00167900(const char *arg0)
{
    s32 info[9];

    if (arg0 == 0) {
        func_001675D0(0, D_0041AAA8);
        return 0;
    }
    func_00168B08(arg0, info);
    if (info[1] == 0) {
        func_00168220(arg0, D_003C9E10);
        func_001661B8(0x8200);
        func_00118B60(0);
        func_001661B8(0x8201);
        if (func_00167600(info, D_003C9E10) == 0) {
            if (D_003C9F58 != 2)
                format_deci2_debug_output(D_0041AAD8, D_003C9E10);
            func_001675D0(0, D_0041AB00);
            return 0;
        }
    }
    return info[1];
}
