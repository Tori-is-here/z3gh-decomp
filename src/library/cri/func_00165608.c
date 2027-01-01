#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x2D];
    s32 unknown_30;
    s32 unknown_34;
} Object;

extern const char D_0041A4E0[];

void func_001661B8(s32);
s32 func_00166450(s32, s32, s32 *);
void func_001655B0(void);
void format_deci2_debug_output(const char *, ...);

void func_00165608(Object *arg0)
{
    s32 busy = 1;
    s32 count = 0;

    while (busy == 1) {
        s32 result;
        func_001661B8(0x1100);
        result = func_00166450(arg0->unknown_30, 1, &busy);
        func_001661B8(0x1101);
        if (result < 0) {
            arg0->unknown_02 = 9;
            arg0->unknown_34 = result;
            break;
        }
        func_001655B0();
        count++;
        if (count > 0x9000) {
            format_deci2_debug_output(D_0041A4E0);
            break;
        }
    }
}
