#include "m2c_prelude.h"
s32 func_00145040(s32, s32, s32, s32 *);
s32 func_00145200(s32,s32,f32);
void func_002BD7D0(u64, u8);
void func_002E6BD0(void);
void store_render_scalar_scaled_by_255(f32);
extern u8 *g_mode_reset_word_00428500;
extern u16 D_0058664C[], D_0058664E[], D_005866AC[], D_00586704[], D_00586706[], D_00586764[];
typedef struct Settings { u8 pad[0x2C]; s16 selection; u8 pad2[2]; f32 values[3]; } Settings;
extern Settings D_00496098[];
extern f32 D_004960D0[];
extern void func_002DE650(void), func_002DED40(void), func_002E27B0(void);
void func_002E3ED0(void)
{
    u8 *state;
    u32 buttons;
    u32 held;
    f32 value;
    Settings *settings;
    state = g_mode_reset_word_00428500;
    buttons = *D_0058664E | *D_00586706;
    held = *D_0058664C | *D_005866AC | (*D_00586704 | *D_00586764);
    settings = D_00496098;
    if (buttons & 1) {
        func_002BD7D0(0x0040000020000000ULL, 3);
        return;
    }
    if (held & 0x10) {
        *((s16 *)(state + 0x448)) -= 1;
        if (*((s16 *)(state + 0x448)) < 0) {
            *((s16 *)(state + 0x448)) = 0;
        }
        value = (*((s16 *)(state + 0x448))) ? (*((s16 *)(state + 0x448))) : (1.0f);
        settings->selection = value;
        store_render_scalar_scaled_by_255(settings->selection);
    } else if (held & 0x40) {
        *((s16 *)(state + 0x448)) += 1;
        if (*((s16 *)(state + 0x448)) > 0x80) {
            *((s16 *)(state + 0x448)) = 0x80;
        }
        value = (*((s16 *)(state + 0x448))) ? (*((s16 *)(state + 0x448))) : (1.0f);
        settings->selection = value;
        store_render_scalar_scaled_by_255(settings->selection);
    }
    if (buttons & 8) {
        Settings *reset = (Settings *)(&D_00496098);
        value = 26.0f;
        *((s16 *)(g_mode_reset_word_00428500 + 0x448)) = 26;
        reset->selection = value;
        store_render_scalar_scaled_by_255(reset->selection);
    }
    if (buttons & 0x1000) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f))
            func_00145040(0, 0, 3, 0);
        *((f32 *)(state + 0x3b4)) = 0.0f;
        *((void (**)(void))(state + 0x378)) = func_002E27B0;
        func_002E6BD0();
        *((s32 *)(state + 0x3c8)) = 0;
        *((s32 *)(state + 0x3c4)) = 0;
        *((void (**)(void))(state + 0x39c)) = func_002DED40;
        *((void (**)(void))(state + 0x3a0)) = func_002DE650;
    }
}
