#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    void *unknown_0C;
    u8 pad_10[0x62];
    s8 unknown_72;
    u8 pad_73[0x29];
    u32 unknown_9C;
    s32 unknown_A0;
} Object;

extern s32 D_003C795C;
extern s32 D_003C79A8;
extern s32 D_003BB414;

s32 func_00159EE8(void *);
void func_00160A70(void);
void func_0015FEA0(Object *, s32 *, s32 *);

s32 func_00160EE0(Object *arg0)
{
    s32 result;
    s32 saved;
    s32 first;
    s32 second;

    if (arg0->unknown_72 == 0)
        return 0;
    result = func_00159EE8(arg0->unknown_0C);
    func_00160A70();
    saved = D_003C795C;
    D_003C795C = 0;
    func_0015FEA0(arg0, &first, &second);
    D_003C795C = saved;
    arg0->unknown_9C = (f32)first / (f32)second * (f32)D_003C79A8;
    arg0->unknown_A0 = D_003BB414;
    return result;
}
