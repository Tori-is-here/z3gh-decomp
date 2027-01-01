#include "common.h"

typedef struct Interface Interface;
typedef struct Methods {
    u8 pad_00[0x18];
    void (*unknown_18)(Interface *, s32, s32, s32);
} Methods;

struct Interface {
    Methods *methods;
};

void func_0018CCF8(Interface *arg0, s32 arg1, s32 arg2) { arg0->methods->unknown_18(arg0, 0, arg1, arg2); }
