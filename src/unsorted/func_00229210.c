#include "m2c_prelude.h"

typedef struct {
    u8 unknown_00[0x12];
    u16 pressed;
    u8 unknown_14[0xA4];
} Pad;

typedef struct {
    u8 unknown_0000[0x10B0];
    u32 flags;
    u8 unknown_10B4[0xC];
    s16 pad;
} BattleMode;

typedef struct {
    u8 unknown_0000[0x8918];
    s32 character_count;
} RenderData;

typedef struct {
    u8 unknown_00[0x1A];
    s16 pad;
} Player;

extern BattleMode *D_00427A04;
extern RenderData *g_render_data_base;
extern Pad g_pads[];
extern s8 D_00541874[];
extern s32 D_00541880[];

extern Player *func_0021EA30(s32 index);

static inline u32 get_pressed(s32 pad)
{
    return pad != -1 ? g_pads[pad].pressed : 0;
}

s32 func_00229210(void)
{
    s32 opened = 0;
    s32 toggled;
    s32 confirmed;
    u16 pressed;
    s32 i;

    if (D_00427A04->flags & 2) {
        return 0;
    }

    if (D_00427A04->pad != -1) {
        pressed = g_pads[D_00427A04->pad].pressed;
        if ((pressed & 0x502) == 0x502) {
            if (D_00541880[0] == 0) {
                opened = 1;
            }
            D_00541880[0] ^= 1;
        }
        if ((pressed & 8) && D_00541880[0] == 0) {
            opened = 1;
            D_00541874[0] = 0;
            D_00541880[0] = 1;
        }
    } else {
        toggled = 0;
        confirmed = 0;
        for (i = 0; i < g_render_data_base->character_count; i++) {
            pressed = get_pressed(func_0021EA30(i)->pad);
            if ((pressed & 0x502) == 0x502) {
                toggled = 1;
            }
            if (pressed & 8) {
                confirmed = 1;
                D_00541874[0] = 0;
            }
        }
        if (toggled) {
            if (D_00541880[0] == 0) {
                opened = 1;
            }
            D_00541880[0] ^= 1;
        } else if (confirmed && D_00541880[0] == 0) {
            D_00541880[0] = 1;
        }
    }
    return opened;
}
