#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
} Object;

void func_00171598(s8 *);
void func_001713C0(void);
void func_001713D8(void);

extern s8 D_0041C538;
extern s8 D_0041C560;
extern s8 D_0041C588;
extern s32 D_004392A0;

void func_00171948(s32 arg0, u32 arg1, s32 arg2, s32 arg3)
{
    Object *temp_s0;

    if (arg1 >= 6) {
        func_00171598(&D_0041C538);
    }
    if ((arg0 < 0) || ((s32)arg1 >= 8)) {
        func_00171598(&D_0041C560);
    }
    func_001713C0();
    temp_s0 = (u8 *)&D_004392A0 + (((arg0 * 6) + arg1) * 8);
    if (temp_s0->unknown_00 != 0) {
        func_00171598(&D_0041C588);
    }
    temp_s0->unknown_00 = arg2;
    temp_s0->unknown_04 = arg3;
    func_001713D8();
}
