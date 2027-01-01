#include "common.h"

typedef struct Info {
    s32 words[32];
} Info;

typedef struct Object {
    u8 pad_000[0x58];
    Info info;
} Object;

s32 func_0017C8D0(Object *);
s32 func_00176C48(Object *, u32);

void func_00176D90(Object *arg0, Info *arg1)
{
    if (func_0017C8D0(arg0) != 0) {
        func_00176C48(NULL, 0xFF03020C);
        return;
    }
    *arg1 = arg0->info;
}
