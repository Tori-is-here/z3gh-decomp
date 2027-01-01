#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x2D];
    s32 unknown_30;
} Object;

extern Object D_003C7D98;

void func_001713C0(void);
void func_001713D8(void);
void func_001661B8(s32);
s32 func_00166450(s32, s32, s32 *);

s32 func_00165FD8(void)
{
    s32 done;

    if (D_003C7D98.unknown_02 == 2) {
        func_001713C0();
        func_001661B8(0x2400);
        if (func_00166450(D_003C7D98.unknown_30, 1, &done) < 0) {
            func_001661B8(0x2401);
        } else {
            func_001661B8(0x2402);
            if (done != 0) {
                func_001713D8();
                return 1;
            }
        }
        func_001713D8();
    }
    return 0;
}
