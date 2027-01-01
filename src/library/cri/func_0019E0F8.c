#include "common.h"

typedef struct Info {
    s32 words[16];
} Info;

typedef struct Object {
    u8 pad_000[0x90C];
    Info info;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(void *, u32);

s32 func_0019E0F8(Object *arg0, Info *arg1)
{
    s32 result = func_00191F78(arg0);

    if (result != 0)
        return func_00191D58(NULL, 0xFF000114);
    *arg1 = arg0->info;
    return result;
}
