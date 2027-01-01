#include "common.h"

typedef struct Object {
    u8 pad_00[0xA0];
    s16 unknown_A0;
    s16 unknown_A2;
    s16 unknown_A4;
} Object;

extern s16 D_003B789C;
extern s16 D_003B789E;
extern s16 D_003B78A0;
extern const char D_00417AA0[];

s32 sprintf_00127DD8(char *, const char *, ...);
s32 func_00151820(const char *, s32, s16 *, s16 *, s16 *);

s32 func_00152438(Object *arg0, u8 arg1, u8 arg2, s32 arg3, s16 *arg4, s16 *arg5, s16 *arg6)
{
    char text[8];

    if (arg1 >= 4) {
        if (arg2 >= 16) {
            sprintf_00127DD8(text, D_00417AA0, arg3);
            func_00151820(text, 8, arg4, arg5, arg6);
        } else if (arg2 >= 8) {
            if (*(s32 *)&arg0->unknown_A0 == 0 && arg0->unknown_A4 == 0) {
                arg0->unknown_A0 = D_003B789C;
                arg0->unknown_A2 = D_003B789E;
                arg0->unknown_A4 = D_003B78A0;
            }
            *arg4 = arg0->unknown_A0;
            *arg5 = arg0->unknown_A2;
            *arg6 = arg0->unknown_A4;
        } else {
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
        }
    } else {
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
    }
    return 0;
}
