#include "am_pad.h"

/* Clears or sets flags of a controller. */
void func_00320C30(s32 index, u32 flags, s32 set)
{
    switch (set) {
    case 0:
        g_pads[index].flags &= ~flags;
        break;
    case 1:
        g_pads[index].flags |= flags;
        break;
    }
}
