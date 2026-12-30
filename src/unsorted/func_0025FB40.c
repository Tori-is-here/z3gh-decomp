#include "m2c_prelude.h"

typedef struct ScriptVmContext ScriptVmContext;

extern u8 *D_00543284[];

u32 func_0025FB40(u32 *slot_address_field, ScriptVmContext *context)
{
    u8 *display = D_00543284[0];
    if (display != 0) {
        *(s16 *)(display + 0x64) = 1;
    }
    return 1;
}
