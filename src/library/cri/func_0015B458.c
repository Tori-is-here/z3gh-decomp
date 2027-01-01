#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    u8 unknown_01;
    u8 pad_02[0x2];
    void *unknown_04;
} Object;

s32 func_001522E0(void *);
s32 func_00152300(s32);

s32 func_0015B458(Object *arg0)
{
    if (!((func_001522E0(arg0->unknown_04) <= 0) || ((u32)(arg0->unknown_01 - 2) >= 2U))) {
        return func_00152300((s32)arg0->unknown_04);
    }
    return 0;
}
