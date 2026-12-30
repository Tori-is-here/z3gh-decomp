#include "am_pad.h"

/* Reads both controllers and sends the motor values. */
void func_003208A0(void)
{
    s32 i;

    for (i = 0; i < PAD_COUNT; i++) {
        if (func_00320CC0(i) != 0)
            func_00321270(i);
    }
    for (i = 0; i < PAD_COUNT; i++)
        func_001173C0(g_pad_ports[i].port, g_pad_ports[i].slot, g_pad_ports[i].actuators);
}
