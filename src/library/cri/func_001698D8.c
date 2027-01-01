#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    u8 unknown_02;
    u8 pad_03[0x15];
    s32 unknown_18;
} Object;

void format_deci2_debug_output(s32 *);
void func_001661B8(s32);
s32 func_00166530(s32);
void func_00169730(void *);
void func_00169BE8();
extern s32 D_003CA514;
extern s32 D_0041B0F8;

void func_001698D8(Object *arg0)
{
    s32 temp_s0;

    if (arg0 != NULL) {
        if ((u8)arg0->unknown_02 >= 2U) {
            func_00169BE8();
        }
        if (arg0->unknown_01 == 0) {
            func_001661B8(0x5000);
            temp_s0 = func_00166530(arg0->unknown_18);
            func_001661B8(0x5001);
            if ((temp_s0 < 0) && (D_003CA514 == 0)) {
                format_deci2_debug_output(&D_0041B0F8);
            }
        }
        arg0->unknown_00 = 0;
        func_00169730(arg0);
    }
}
