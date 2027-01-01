#include "common.h"

typedef struct Mode {
    u8 tries;
    u8 speed;
    u8 pattern;
    u8 pad;
} Mode;

typedef struct Packet {
    u32 sector;
    u32 count;
    void *buffer;
    Mode mode;
    void *ends;
    s32 *position;
} Packet;

extern Packet D_003A4880;
extern volatile s32 D_003A47B8;
extern u8 D_003A5880[];
extern s32 D_003A5940;
extern s32 D_003A4790;
extern volatile s32 D_003A47E0;
extern volatile s32 D_003A47B4;
extern u8 D_003A5950[];
extern volatile s32 D_003A47A8;
extern const char D_004153A8[];
extern const char D_004153C0[];

s32 func_00118AC8(void);
s32 func_00118970(s32);
void sceSifWriteBackDCache(void *, s32);
void format_deci2_debug_output(const char *, ...);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void (*)(void), void *);
void func_001182C0(void);
s32 SignalSema(s32);

s32 func_00119598(u32 sector, u32 count, void *buffer, Mode *mode)
{
    Packet *packet = &D_003A4880;
    s32 size;

    if (!(D_003A47B8 & 1) && func_00118AC8() == 6)
        return 0;
    if (func_00118970(4) == 0)
        return 0;
    packet->sector = sector;
    packet->count = count;
    packet->buffer = buffer;
    packet->mode.tries = mode->tries;
    packet->mode.speed = mode->speed;
    packet->mode.pattern = mode->pattern;
    packet->ends = D_003A5880;
    packet->position = &D_003A5940;
    switch (mode->pattern) {
    case 0:
        size = count * 2048;
        break;
    case 1:
        size = count * 2328;
        break;
    case 2:
        size = count * 2340;
        break;
    default:
        size = count * 2048;
        break;
    }
    D_003A5940 = 0;
    if (!(D_003A47B8 & 2))
        sceSifWriteBackDCache(buffer, size);
    sceSifWriteBackDCache(D_003A5880, 0x90);
    sceSifWriteBackDCache(packet, 0x18);
    sceSifWriteBackDCache(&D_003A5940, 4);
    if (D_003A4790 > 0)
        format_deci2_debug_output(D_004153A8);
    D_003A47E0 = 1;
    D_003A47B4 = 1;
    if (sceSifCallRpc(D_003A5950, 1, 1, packet, 0x18, 0, 0, func_001182C0, D_003A5880) < 0) {
        D_003A47E0 = 0;
        D_003A47B4 = 0;
        SignalSema(D_003A47A8);
        return 0;
    }
    if (D_003A4790 > 0)
        format_deci2_debug_output(D_004153C0);
    return 1;
}
