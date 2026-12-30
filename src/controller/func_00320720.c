#include "am_pad.h"

/* Opens both controller ports. */
void func_00320720(void)
{
    s32 i;
    s32 j;
    PadPort *port;

    memset(g_pad_reports, 0, sizeof(g_pad_reports));
    memset(g_pads, 0, sizeof(g_pads));
    memset(g_pad_ports, 0, sizeof(g_pad_ports));
    for (i = 0; i < PAD_COUNT; i++) {
        g_pad_ports[i].port = i;
        g_pad_ports[i].slot = 0;
        g_pad_ports[i].work = g_pad_work[i];
    }
    func_00116550(0);
    for (j = 0; j < PAD_COUNT; j++) {
        port = &g_pad_ports[j];
        port->opened = func_00116958(port->port, port->slot, port->work);
    }
}
