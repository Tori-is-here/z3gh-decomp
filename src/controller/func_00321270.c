#include "am_pad.h"

/* Works out what was pressed, released, repeated and held from a new report. */
void func_00321270(s32 index)
{
    PadReport *report = &g_pad_reports[index];
    Pad *pad = &g_pads[index];
    s32 mask;
    s32 *frames;
    u16 held;
    u16 changed;
    u16 stick;

    held = ~report->buttons;
    changed = pad->held ^ held;
    pad->pressed = changed & held;
    pad->released = changed & pad->held;
    pad->held = held;

    switch (pad->type) {
    case PAD_TYPE_DUALSHOCK:
        pad->sticks[0] = report->sticks[0] - 0x80;
        pad->sticks[1] = report->sticks[1] - 0x80;
        pad->sticks[2] = report->sticks[2] - 0x80;
        pad->sticks[3] = report->sticks[3] - 0x80;
        break;
    default:
        pad->sticks[0] = 0;
        pad->sticks[1] = 0;
        pad->sticks[2] = 0;
        pad->sticks[3] = 0;
        break;
    }
    switch (pad->type) {
    case PAD_TYPE_DUALSHOCK:
        pad->digital_sticks[0] = func_003217E0(pad->sticks[0], 0x40);
        pad->digital_sticks[1] = func_003217E0(pad->sticks[1], 0x40);
        pad->digital_sticks[2] = func_003217E0(pad->sticks[2], 0x40);
        pad->digital_sticks[3] = func_003217E0(pad->sticks[3], 0x40);
        break;
    default:
        pad->digital_sticks[0] = 0;
        pad->digital_sticks[1] = 0;
        pad->digital_sticks[2] = 0;
        pad->digital_sticks[3] = 0;
        break;
    }

    stick = 0;
    if (pad->digital_sticks[2] > 0)
        stick |= 0x20;
    if (pad->digital_sticks[2] < 0)
        stick |= 0x80;
    if (pad->digital_sticks[3] > 0)
        stick |= 0x40;
    if (pad->digital_sticks[3] < 0)
        stick |= 0x10;
    if (pad->digital_sticks[0] > 0)
        stick |= 0x2000;
    if (pad->digital_sticks[0] < 0)
        stick |= 0x8000;
    if (pad->digital_sticks[1] > 0)
        stick |= 0x4000;
    if (pad->digital_sticks[1] < 0)
        stick |= 0x1000;
    changed = pad->stick_held ^ stick;
    pad->stick_pressed = changed & stick;
    pad->stick_released = changed & pad->stick_held;
    pad->stick_held = stick;

    pad->repeated = 0;
    pad->stick_repeated = 0;
    if ((pad->pressed | pad->stick_pressed) & PAD_DIRECTIONS) {
        pad->repeated |= (u16)(held & PAD_DIRECTIONS);
        pad->stick_repeated |= (u16)(stick & PAD_DIRECTIONS);
        pad->direction_repeat_timer = 30;
    } else if (pad->direction_repeat_timer == 0) {
        pad->repeated |= (u16)(held & PAD_DIRECTIONS);
        pad->stick_repeated |= (u16)(stick & PAD_DIRECTIONS);
        pad->direction_repeat_timer = 5;
    } else {
        pad->direction_repeat_timer--;
    }
    if ((pad->pressed | pad->stick_pressed) & ~PAD_DIRECTIONS) {
        pad->repeated |= (u16)(held & ~PAD_DIRECTIONS);
        pad->stick_repeated |= (u16)(stick & ~PAD_DIRECTIONS);
        pad->button_repeat_timer = 30;
    } else if (pad->button_repeat_timer == 0) {
        pad->repeated |= (u16)(held & ~PAD_DIRECTIONS);
        pad->stick_repeated |= (u16)(stick & ~PAD_DIRECTIONS);
        pad->button_repeat_timer = 5;
    } else {
        pad->button_repeat_timer--;
    }

    if (pad->has_pressures != 0)
        memcpy(pad->pressures, report->pressures, sizeof(pad->pressures));

    {
        s32 i;

        mask = 1;
        frames = pad->held_frames;
        for (i = 0; i < 16; i++) {
            if (pad->pressed & mask)
                *frames = 1;
            else if (pad->released & mask)
                *frames = -1;
            else if (pad->held & mask)
                *frames += 1;
            else
                *frames -= 1;
            frames++;
            mask <<= 1;
        }
    }
    {
        s32 i;

        mask = 1;
        frames = pad->stick_held_frames;
        for (i = 0; i < 16; i++) {
            if (pad->stick_pressed & mask)
                *frames = 1;
            else if (pad->stick_released & mask)
                *frames = -1;
            else if (pad->stick_held & mask)
                *frames += 1;
            else
                *frames -= 1;
            frames++;
            mask <<= 1;
        }
    }
}
