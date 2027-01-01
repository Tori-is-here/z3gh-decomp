#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void setD4_CHCR(s32);
s32 DeleteSema(s32);

s32 func_00199E08(Object *arg0)
{
    setD4_CHCR(5);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = 0;
    *(volatile u32 *)0x1000B430 = 0;
    DeleteSema(arg0->unknown_40);
    return 1;
}
