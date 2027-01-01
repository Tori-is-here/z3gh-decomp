#include "common.h"

typedef struct Info {
    s32 words[32];
} Info;

typedef struct Object {
    u8 pad_000[0x1D0];
    Info info;
} Object;

s32 func_001828E0(Object *);
s32 func_00180030(Object *, u32);

s32 func_001802E0(Object *arg0, Info *arg1)
{
    if (func_001828E0(arg0) != 0)
        return func_00180030(NULL, 0xFF03020C);
    *arg1 = arg0->info;
    return 0;
}
