#include "am_pad.h"

/* Sets the strength of the large motor. */
void func_00320B50(s32 index, u8 strength)
{
    if (!(g_pads[index].flags & PAD_LOCKED)) {
        g_pad_ports[index].actuators[1] = strength;
        func_001173C0(g_pad_ports[index].port, g_pad_ports[index].slot, g_pad_ports[index].actuators);
    }
}
