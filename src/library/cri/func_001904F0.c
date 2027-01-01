#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    const s32 *unknown_04;
    u8 pad_08[0x8];
    s32 unknown_10;
    u8 pad_14[0x8];
    s32 unknown_1C;
} Object;

extern const s32 D_0041EB38[];

s32 func_001905A8(void *, s32, s32 *);
void func_00190728(void *, s32, Object *);
void func_00190830(void *, s32, Object *);
void func_00190EB8(void *, s32, Object *);

s32 func_001904F0(void *arg0, s32 arg1, Object *arg2)
{
    s32 size;
    s32 result = func_001905A8(arg0, arg1, &size);

    if (result == 0)
        return 0;
    arg2->unknown_10 = result;
    if (result == -1)
        return 1;
    if (size > 0)
        arg2->unknown_1C = size * 50;
    arg2->unknown_04 = D_0041EB38;
    func_00190728(arg0, arg1, arg2);
    func_00190830(arg0, arg1, arg2);
    func_00190EB8(arg0, arg1, arg2);
    return 1;
}
