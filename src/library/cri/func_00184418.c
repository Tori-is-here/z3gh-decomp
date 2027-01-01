#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0x20];
    u32 unknown_24;
} Object;

void func_0018B740(s32 *);
extern s32 D_0041CEC8;
extern s32 D_0041CEF8;

s32 func_00184418(Object *arg0)
{
    s32 var_a0;

    var_a0 = 1;
    if (arg0->unknown_00 == 2) {
        func_0018B740(&D_0041CEC8);
        var_a0 = 0;
    }
    if ((u32)arg0->unknown_24 >= 3U) {
        func_0018B740(&D_0041CEF8);
        var_a0 = 0;
    }
    return var_a0;
}
