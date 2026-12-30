#include "am_pad.h"

/* Turns the small motor on or off. */
void func_00320A60(s32 index, u8 on)
{
    if (!(g_pads[index].flags & PAD_LOCKED)) {
        if (on)
            on = 1;
        g_pad_ports[index].actuators[0] = on;
        func_001173C0(g_pad_ports[index].port, g_pad_ports[index].slot, g_pad_ports[index].actuators);
    }
}
