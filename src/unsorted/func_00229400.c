#include "m2c_prelude.h"

typedef struct Pad { u16 held; u16 pressed; u16 unknown_04; u16 repeated; u8 unknown_08[0x58]; u16 held_right; u16 pressed_right; u16 unknown_64; u16 repeated_right; u8 unknown_68[0x50]; } Pad;
extern Pad D_0058664C[];
void func_00229400(s8 *output, s32 side)
{
    u16 pressed = D_0058664C[side].pressed;
    u16 other = D_0058664C[side].pressed_right;
    u16 held = D_0058664C[side].held;
    u16 repeated = D_0058664C[side].repeated | D_0058664C[side].repeated_right;
    if (repeated & 0x10)
        output[0]++;
    if (repeated & 0x40)
        output[0]--;
    if (repeated & 0x80)
        output[1]--;
    if (repeated & 0x20)
        output[1]++;
    if (pressed & 0x4000)
        output[2] = 1;
    if (pressed & 0x1000)
        output[3] = 1;
    if (pressed & 8)
        output[4] = 1;
    if (pressed & 1)
        output[5] = 1;
    if (held | (other | (pressed | repeated)))
        output[6] = 0;
    if (pressed & 0x800)
        output[7] |= 1;
    if (pressed & 0x200)
        output[7] |= 2;
    if (pressed & 0x400)
        output[7] |= 4;
    if (pressed & 0x100)
        output[7] |= 8;
    if (held & 0x800)
        output[8] |= 1;
    if (held & 0x200)
        output[8] |= 2;
    if (held & 0x400)
        output[8] |= 4;
    if (held & 0x100)
        output[8] |= 8;
}
