#include "common.h"

extern s32 D_003C8640;

void *func_00166F08(u32 arg0)
{
    if (arg0 >= 0x10) {
        return 0;
    }
    return (u8 *)&D_003C8640 + (arg0 * 0x44);
}
