#include "common.h"

typedef struct SemaParam {
    s32 count;
    s32 max;
    s32 initial;
    s32 waiting;
    u32 attribute;
    const void *option;
} SemaParam;

extern const char D_004149D0[];

s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 func_00115E00(s32, s32);
s32 func_0010B518(s32, s32, s32, s32);
s32 func_00115FB0(s32, s32 (*)(s32, s32, s32, s32), s32);

s32 func_0010B2D8(s32 arg0)
{
    SemaParam sema;
    s32 status;
    s32 id;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    if ((status & 0x10000) == 0)
        return 0x80008008;
    sema.max = 1;
    sema.initial = 0;
    sema.option = D_004149D0;
    id = CreateSema(&sema);
    if (id < 0)
        return 0x80008003;
    arg0 = func_00115FB0(func_00115E00(0, arg0), func_0010B518, id);
    if (arg0 < 0) {
        DeleteSema(id);
        return arg0;
    }
    WaitSema(id);
    DeleteSema(id);
    return 0;
}
