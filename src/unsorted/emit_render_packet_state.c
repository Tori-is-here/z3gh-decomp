#include "m2c_prelude.h"

extern u8 *D_00427EA8;
extern s32 D_00427EF0, D_00427F10, D_00427F14, D_00427F18, D_00427F1C;
extern u8 *D_00427EFC;
extern u64 D_00434690[];
extern u128 D_004346A0[];

void emit_render_packet_state(s32 mode)
{
    u8 *packet;
    u64 tag;

    packet = D_00427EA8;
    if (mode == -1)
        mode = D_00427F1C;
    else
        D_00427F1C = mode;

    switch (D_00427EF0) {
    case 0:
        break;
    case 2:
        tag = D_00434690[0] & ~(u64)7;
        if (mode != 0)
            tag |= 2;
        else
            tag |= 1;
        goto emit_tag;
    case 6:
        tag = D_00434690[0] & ~(u64)7;
        switch (mode) {
        case 1: tag |= 4; break;
        case 2: tag |= 5; break;
        case 0:
        default: tag |= 3; break;
        }
        emit_tag:
        *(u64 *)(packet + 0x00) = tag;
        *(u64 *)(packet + 0x08) = 0;
        *(u128 *)(packet + 0x10) = D_004346A0[0];
        D_00427EA8 = packet + 0x20;
        D_00427F10 = (s32)((u32)D_00427F10 + 2);
        D_00427F14 = (s32)((u32)D_00427F14 + 2);
        D_00427F18 = (s32)((u32)D_00427F18 + 2);
        break;
    default: {
        u8 *previous = D_00427EFC;
        *(s8 *)(previous + 0x0E) = (s8)D_00427F14;
        *(s32 *)(previous + 0x14) = D_00427F18;
        *(u32 *)(packet + 0x00) = 0;
        *(u32 *)(packet + 0x04) = 0;
        *(u64 *)(packet + 0x08) = 0x6C01C00000000000ULL;
        *(s32 *)(packet + 0x10) = mode;
        *(u32 *)(packet + 0x14) = 0;
        *(u32 *)(packet + 0x20) = 0x14000008;
        *(u32 *)(packet + 0x24) = 0;
        *(u32 *)(packet + 0x28) = 0;
        *(u32 *)(packet + 0x2C) = 0;
        D_00427EA8 = packet + 0x30;
        D_00427F10 = (s32)((u32)D_00427F10 + 3);
        D_00427F14 = 1;
        D_00427F18 = 0;
        D_00427EFC = packet;
        break;
    }
    }
}
