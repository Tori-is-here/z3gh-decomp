#include "am_pad.h"

/* Stops both motors of a controller. */
void func_00320990(s32 index)
{
    memset(g_pad_ports[index].actuators, 0, sizeof(g_pad_ports[index].actuators));
    func_001173C0(g_pad_ports[index].port, g_pad_ports[index].slot, g_pad_ports[index].actuators);
}
