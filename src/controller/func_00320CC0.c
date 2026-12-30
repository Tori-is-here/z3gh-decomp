#include "am_pad.h"

enum { PAD_STEP_IDENTIFY, PAD_STEP_LOCK_ANALOG, PAD_STEP_WAIT_ALIGN, PAD_STEP_ALIGN, PAD_STEP_READY };

/* Takes a controller through its set-up steps. Returns 1 once a report has been read. */
s32 func_00320CC0(s32 index)
{
    PadReport *report = &g_pad_reports[index];
    Pad *pad = &g_pads[index];
    PadPort *port = &g_pad_ports[index];
    void *work;
    s32 id;
    s32 extended_id;
    s32 count;
    s32 i;

    if (port->opened == 0) {
        if (index == 0)
            work = g_pad_work[0];
        else
            work = g_pad_work[1];
        port->opened = func_00116958(port->port, port->slot, work);
        if (port->opened != 0)
            return 0;
    }

    switch (func_00116D60(port->port, port->slot)) {
    case 0:
        pad->state = 0;
        pad->type = 0;
        pad->has_pressures = 0;
        port->analog_locked = 0;
        port->step = PAD_STEP_IDENTIFY;
        clear_mtap_record_preserving_fields(pad);
        memset(report, 0, sizeof(*report));
        return 0;
    case 7:
        pad->state = 1;
        pad->type = 0;
        pad->has_pressures = 0;
        port->step = PAD_STEP_IDENTIFY;
        clear_mtap_record_preserving_fields(pad);
        memset(report, 0, sizeof(*report));
        return 0;
    case 5:
        pad->state = 2;
        clear_mtap_record_preserving_fields(pad);
        memset(report, 0, sizeof(*report));
        return 0;
    }

    id = func_001171D0(port->port, port->slot, 1, 0);
    extended_id = func_001171D0(port->port, port->slot, 2, 0);
    if (extended_id > 0)
        id = extended_id;

    switch (port->step) {
    case PAD_STEP_IDENTIFY:
        pad->type = id;
        if (pad->type != 0) {
            switch (pad->type) {
            case PAD_TYPE_DIGITAL:
                if (port->analog_locked == 0)
                    port->step = PAD_STEP_LOCK_ANALOG;
                else
                    port->step = PAD_STEP_ALIGN;
                break;
            default:
                port->step = PAD_STEP_ALIGN;
                break;
            }
        }
        break;
    case PAD_STEP_LOCK_ANALOG:
        if (func_001171D0(port->port, port->slot, 4, -1) <= 0) {
            port->step = PAD_STEP_ALIGN;
        } else if (func_00117308(port->port, port->slot, 1, 0) == 1) {
            port->analog_locked = 1;
            port->step = PAD_STEP_IDENTIFY;
        }
        break;
    case PAD_STEP_ALIGN:
        count = func_00116F90(port->port, port->slot, -1, 0);
        if (count > 6)
            count = 6;
        port->actuator_count = count;
        pad->actuators = port->actuator_count;
        if (port->actuator_count == 0) {
            port->step = PAD_STEP_WAIT_ALIGN;
        } else {
            for (i = 0; i < 8; i++) {
                if (i < port->actuator_count)
                    port->actuator_align[i] = i;
                else
                    port->actuator_align[i] = 0xFF;
            }
            if (func_00117480(port->port, port->slot, port->actuator_align) == 1)
                port->step = PAD_STEP_WAIT_ALIGN;
        }
        break;
    case PAD_STEP_WAIT_ALIGN:
        if (func_001176C0(port->port, port->slot) != 1)
            port->step = PAD_STEP_READY;
        if (func_00117720(port->port, port->slot) == 1) {
            pad->has_pressures = 1;
            port->step = PAD_STEP_READY;
        }
        break;
    case PAD_STEP_READY:
        if (pad->type != id) {
            pad->type = 0;
            pad->has_pressures = 0;
            port->step = PAD_STEP_IDENTIFY;
        } else if (func_00116CA8(port->port, port->slot, report) == 0) {
            pad->type = 0;
            pad->has_pressures = 0;
            port->step = PAD_STEP_IDENTIFY;
        } else if (report->error != 0) {
            pad->type = 0;
            pad->has_pressures = 0;
            port->step = PAD_STEP_IDENTIFY;
        } else {
            pad->state = 3;
            return 1;
        }
        break;
    }

    pad->state = 2;
    clear_mtap_record_preserving_fields(pad);
    memset(report, 0, sizeof(*report));
    return 0;
}
