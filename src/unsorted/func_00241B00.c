#include "m2c_prelude.h"

/* What changed on the display, and the eight numbers it shows. */
typedef struct Values {
    u16 changed;
    u16 unknown_02;
    s16 hits;
    s16 unknown_06, unknown_08, unknown_0A, unknown_0C, unknown_0E, unknown_10, unknown_12;
} Values;

typedef struct Gauge {
    u8 unknown_00[0x4C];
    Values values;
    u8 unknown_60[0x50];
    f32 times[8];
} Gauge;

typedef struct Panel {
    u8 unknown_00[0x70];
} Panel;

typedef struct Globals {
    u8 unknown_0000[0x10F0];
    u8 *textures;
} Globals;

typedef struct Screen {
    u8 unknown_000[0x3A0];
    Panel panels[2];
} Screen;

extern Globals *D_00427A04;
extern Screen D_00541CE0;
extern f32 D_00428304;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s32 func_0021EA20(s32);
extern Gauge *func_0021EC40(s32);
extern Gauge *func_0021EA50(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void func_00243250(s32, Panel *, Gauge *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_00241B00(s32 side)
{
    Gauge *gauge;
    Values *shown;
    Panel *panel;
    s32 index;
    Values *current;
    Globals *globals = D_00427A04;

    index = func_0021EA20(side);
    gauge = func_0021EC40(index);
    current = &func_0021EA50(index)->values;
    shown = &gauge->values;
    panel = &D_00541CE0.panels[side];
    use_textures(globals->textures, 0x4001000);
    if (current->hits < shown->hits) {
        shown->changed |= 0x1;
        gauge->times[0] = 0.0f;
        if (shown->hits > 9999)
            shown->hits = 9999;
    }
    if (shown->changed & 0x1) {
        gauge->times[0] += D_00428304;
        if (gauge->times[0] > 90.0f) {
            shown->changed ^= 0x1;
            gauge->times[0] = 0.0f;
        }
    }
    if (current->unknown_06 != shown->unknown_06 && shown->unknown_06 != 0) {
        shown->changed |= 0x2;
        gauge->times[1] = 0.0f;
        if (shown->unknown_06 > 9999)
            shown->unknown_06 = 9999;
    } else if (shown->unknown_06 != 0) {
        gauge->times[1] += D_00428304;
        if (gauge->times[1] >= 90.0f) {
            gauge->times[1] = 0.0f;
            shown->unknown_06 = 0;
        }
    } else {
        shown->changed &= ~0x2;
    }
    if (current->unknown_08 != shown->unknown_08 && shown->unknown_08 != 0) {
        shown->changed |= 0x4;
        gauge->times[2] = 0.0f;
        if (shown->unknown_08 > 9999)
            shown->unknown_08 = 9999;
    } else if (shown->unknown_08 != 0) {
        gauge->times[2] += D_00428304;
        if (gauge->times[2] >= 90.0f) {
            gauge->times[2] = 0.0f;
            shown->unknown_08 = 0;
        }
    } else {
        shown->changed &= ~0x4;
    }
    if (current->unknown_0A < shown->unknown_0A) {
        shown->changed |= 0x8;
        gauge->times[3] = 0.0f;
        if (shown->unknown_0A > 9999)
            shown->unknown_0A = 9999;
    }
    if (shown->changed & 0x8) {
        gauge->times[3] += D_00428304;
        if (gauge->times[3] > 90.0f) {
            shown->changed ^= 0x8;
            gauge->times[3] = 0.0f;
        }
    }
    if (current->unknown_0C > shown->unknown_0C) {
        gauge->times[4] = 0.0f;
        shown->changed &= ~0x30;
        shown->changed |= 0x20;
    } else if (current->unknown_0C < shown->unknown_0C) {
        gauge->times[4] = 0.0f;
        shown->changed &= ~0x30;
        shown->changed |= 0x10;
    }
    if (shown->changed & 0x30) {
        gauge->times[4] += D_00428304;
        if (gauge->times[4] > 90.0f) {
            shown->changed &= ~0x30;
            gauge->times[4] = 0.0f;
        }
    }
    if (current->unknown_0E > shown->unknown_0E) {
        gauge->times[5] = 0.0f;
        shown->changed &= ~0xC0;
        shown->changed |= 0x80;
    } else if (current->unknown_0E < shown->unknown_0E) {
        gauge->times[5] = 0.0f;
        shown->changed &= ~0xC0;
        shown->changed |= 0x40;
    }
    if (shown->changed & 0xC0) {
        gauge->times[5] += D_00428304;
        if (gauge->times[5] > 90.0f) {
            shown->changed &= ~0xC0;
            gauge->times[5] = 0.0f;
        }
    }
    if (current->unknown_10 < shown->unknown_10 && shown->unknown_10 != 0) {
        shown->changed |= 0x100;
        gauge->times[6] = 0.0f;
        if (shown->unknown_10 > 9999)
            shown->unknown_10 = 9999;
    }
    if (shown->changed & 0x100) {
        gauge->times[6] += D_00428304;
        if (gauge->times[6] > 90.0f) {
            shown->changed ^= 0x100;
            gauge->times[6] = 0.0f;
        }
    }
    if (current->unknown_12 < shown->unknown_12) {
        shown->changed |= 0x200;
        gauge->times[7] = 0.0f;
        if (shown->unknown_12 > 9999)
            shown->unknown_12 = 9999;
    }
    if (shown->changed & 0x200) {
        gauge->times[7] += D_00428304;
        if (gauge->times[7] > 90.0f) {
            shown->changed ^= 0x200;
            gauge->times[7] = 0.0f;
        }
    }
    func_00243250(side, panel, gauge, 0);
}
