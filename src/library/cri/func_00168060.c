#include "common.h"

typedef struct Info {
    s32 unknown_00;
    s32 status;
    s32 words[7];
} Info;

extern char D_003C9E10[];
extern s32 D_003C9F58;
extern const char D_0041AAD8[];

s32 func_00168B08(const char *, Info *);
void func_00168220(const char *, char *);
void func_001661B8(s32);
s32 func_00118B60(s32);
s32 func_00167600(Info *, const char *);
void format_deci2_debug_output(const char *, ...);

s32 func_00168060(const char *arg0)
{
    Info info;

    func_00168B08(arg0, &info);
    if (info.status == 0) {
        func_00168220(arg0, D_003C9E10);
        func_001661B8(0x8400);
        func_00118B60(0);
        func_001661B8(0x8401);
        if (func_00167600(&info, D_003C9E10) == 0) {
            if (D_003C9F58 != 2)
                format_deci2_debug_output(D_0041AAD8, D_003C9E10);
            return 0;
        }
    }
    return info.status;
}
