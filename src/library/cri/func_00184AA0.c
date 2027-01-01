#include "common.h"

typedef struct Hooks {
    u8 pad_00[0x2C];
    void (*unknown_2C)(s32, s32);
    s32 unknown_30;
} Hooks;

Hooks *func_00185CF8(void);

void func_00184AA0(s32 arg0)
{
    Hooks *hooks = func_00185CF8();

    hooks->unknown_2C(hooks->unknown_30, arg0);
}
