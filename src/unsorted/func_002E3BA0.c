#include "m2c_prelude.h"

typedef struct {
    u8 unknown0[0x1E];
    s16 screen_x;
    s16 screen_y;
    s32 offset_x;
    s32 offset_y;
    u8 unknown2C[0xC];
    f32 volume;
} Settings;

typedef struct {
    u8 unknown0[0x378];
    void (*update)(void);
    u8 unknown37C[0x20];
    void (*draw)(void);
    void (*finish)(void);
    u8 unknown3A4[0x10];
    s32 state;
    u8 unknown3B8[0xC];
    s32 unknown3C4;
    s32 unknown3C8;
} SceneState;

extern void adjust_gs_display_origin(s32, s32);
extern void func_002BD7D0(u64, u8);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_002E6BD0(void);
extern void func_002E27B0(void);
extern void func_002DED40(void);
extern void func_002DDF80(void);
extern u16 D_0058664C[], D_0058664E[], D_005866AC[], D_00586704[], D_00586706[], D_00586764[];
extern u8 D_00496098[];
extern f32 D_004960D0[];
extern SceneState *g_mode_reset_word_00428500;

static inline void move_offset(Settings *settings, s32 held)
{
    s32 step = 1;

    if (held & 0x800)
        step = 5;
    if (held & 0x10) {
        if (settings->offset_y > -320)
            settings->offset_y -= step;
    } else if (held & 0x40) {
        if (settings->offset_y < 450)
            settings->offset_y += step;
    }
    if (held & 0x20) {
        if (settings->offset_x < 960)
            settings->offset_x += step;
    } else if (held & 0x80) {
        if (settings->offset_x > -960)
            settings->offset_x -= step;
    }
}

static inline void move_screen(Settings *settings, s32 held)
{
    s32 step = 1;

    if (held & 0x800)
        step = step * 5;
    if (held & 0x20) {
        settings->screen_x += (s16)(step * 5);
        if (settings->screen_x > 635)
            settings->screen_x = 635;
    } else if (held & 0x80) {
        settings->screen_x -= (s16)(step * 5);
        if (settings->screen_x < -635)
            settings->screen_x = -635;
    }
    if (held & 0x10) {
        settings->screen_y -= (s16)step;
        if (settings->screen_y < -25)
            settings->screen_y = -25;
    } else if (held & 0x40) {
        settings->screen_y += (s16)step;
        if (settings->screen_y > 25)
            settings->screen_y = 25;
    }
    adjust_gs_display_origin(settings->screen_x, settings->screen_y);
}

static inline void reset_screen(void)
{
    Settings *settings = (Settings *)D_00496098;

    settings->screen_x = 0;
    settings->screen_y = 0;
    settings->offset_x = 0;
    settings->offset_y = 0;
}

void func_002E3BA0(void)
{
    SceneState *scene = g_mode_reset_word_00428500;
    Settings *settings = (Settings *)D_00496098;
    s32 pressed = D_0058664E[0] | D_00586706[0];
    s32 held = D_0058664C[0] | D_005866AC[0] | (D_00586704[0] | D_00586764[0]);
    s32 modifier;

    if (pressed & 1) {
        func_002BD7D0((u64)0x400010 << 32, 3);
        return;
    }
    modifier = D_0058664C[0] | D_00586704[0];
    if (modifier & 0x2000) {
        move_offset(settings, held);
    } else if (modifier & 0x8000) {
        move_screen(settings, held);
    }
    if (pressed & 8) {
        reset_screen();
        adjust_gs_display_origin(settings->screen_x, settings->screen_y);
    }
    if (pressed & 0x1000) {
        func_00145200(0, 0, D_004960D0[0]);
        if (D_004960D0[0] > 0.0f)
            func_00145040(0, 0, 3, 0);
        scene->state = 0;
        scene->update = func_002E27B0;
        func_002E6BD0();
        scene->unknown3C8 = 0;
        scene->unknown3C4 = 0;
        scene->draw = func_002DED40;
        scene->finish = func_002DDF80;
    }
}
