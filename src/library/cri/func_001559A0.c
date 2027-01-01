#include "common.h"

s32 func_001559A0(s32 arg0)
{
    s32 sectors = arg0 / 0x800;

    if (arg0 - sectors * 0x800 > 0)
        sectors++;
    return sectors;
}
