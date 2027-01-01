#include "common.h"

typedef struct Object {
    u8 pad_00[0x194];
    s32 unknown_194;
    s32 unknown_198;
} Object;

s32 func_00189848(void *);
void *func_0016F5A0(s32, s32, s32);
s32 func_0018B740(s32, ...);
void func_00184548(void *);

extern s32 D_0041E188;

void *func_00189870(Object *arg0)
{
    s32 var_v0;

    var_v0 = func_00189848((u8 *)arg0 + 0xC);
    if (var_v0 == 0) {
        return var_v0;
    }
    var_v0 = func_0016F5A0(arg0->unknown_194, arg0->unknown_198, 0);
    if (var_v0 != 0) {
        return var_v0;
    }
    func_0018B740((s32)&D_0041E188);
    func_00184548(arg0);
    return var_v0;
}
