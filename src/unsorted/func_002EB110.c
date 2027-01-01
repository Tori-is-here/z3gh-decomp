#include "m2c_prelude.h"

typedef struct Controls {
    s8 mode;
    s8 vibration;
    s8 buttons[8];
} Controls;

typedef struct Settings {
    s16 unknown_00;
    s16 unknown_02;
    s16 unknown_04;
    Controls custom[2];
    u8 unknown_1A[4];
    s16 x;
    s16 y;
    u8 unknown_22[2];
    s32 unknown_24;
    s32 unknown_28;
    s16 brightness;
    u8 unknown_2E[2];
    s32 is_stereo;
    f32 music;
    f32 effects;
    f32 voices;
    s8 unknown_40;
    s8 language;
} Settings;

typedef struct Save {
    u8 unknown_00000[0x2BAD2];
    Controls controls[2];
    u8 unknown_2BAE6[2];
    Settings settings;
} Save;

typedef struct Layout {
    s8 buttons[8];
} Layout;

extern const Layout D_0040FD60[];
extern u8 D_00496098[];
extern s8 D_004960D9[];
extern s8 D_00427D70;
extern const char D_00426A90[];
extern const char D_00426AB0[];
extern const char D_00426AD0[];
extern const char D_00426AF0[];
extern void *queue_file_category_path(s32, const char *, u32);
extern void *memcpy(void *, const void *, u32);
extern void store_render_scalar_scaled_by_255(f32);
extern void func_00320C30(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void func_00161300(s32);
extern s32 call_sif_rpc_operation_0x1c(s32);
extern void adjust_gs_display_origin(s32, s32);

static inline void set_language(s32 language)
{
    const char *first[2] = {D_00426A90, D_00426AB0};
    const char *second[2] = {D_00426AD0, D_00426AF0};
    if (language < 0 || language >= 2)
        language = 1;
    D_004960D9[0] = language;
    queue_file_category_path(2, first[language], 0);
    queue_file_category_path(3, second[language], 1);
}

static inline void reset_buttons(s32 port, Save *save)
{
    Controls *controls = &save->controls[port];
    memcpy(controls->buttons, &D_0040FD60[controls->mode], 8);
    memcpy(save->settings.custom[port].buttons, &D_0040FD60[2], 8);
}

static inline void apply_sound(void)
{
    Settings *settings = (Settings *)D_00496098;
    s32 i;
    set_audio_route_gain(0, settings->music);
    for (i = 1; i < 4; i++)
        set_audio_route_gain(i, settings->voices);
    if (settings->is_stereo == 0) {
        func_00161300(1);
        call_sif_rpc_operation_0x1c(0);
    } else {
        func_00161300(0);
        call_sif_rpc_operation_0x1c(1);
    }
}

static inline void clear_port(Save *save, s32 port)
{
    Controls *controls = &save->controls[port];
    Controls *custom = &save->settings.custom[port];
    controls->mode = 0;
    controls->vibration = 0;
    custom->mode = 0;
    custom->vibration = 0;
}

/* Fills a new save with the default settings and applies them. */
void func_002EB110(Save *save)
{
    s32 i;
    Settings *settings = &save->settings;
    settings->unknown_40 = 1;
    /* The number of parentheses decides the registers. */
    if (((((D_00427D70 != -1))))) {
        settings->language = D_00427D70;
    } else {
        settings->language = 1;
    }
    set_language(settings->language);
    settings->x = 0;
    settings->y = 0;
    settings->unknown_24 = 0;
    settings->unknown_28 = 0;
    settings->unknown_00 = 1;
    settings->unknown_02 = 1;
    settings->unknown_04 = -1;
    clear_port(save, 0);
    clear_port(save, 1);
    reset_buttons(0, save);
    reset_buttons(1, save);
    {
        f32 value = 26.0f;
        settings->brightness = value;
        store_render_scalar_scaled_by_255(settings->brightness);
    }
    settings->is_stereo = 1;
    settings->music = 1.0f;
    settings->effects = 1.0f;
    settings->voices = 1.0f;
    for (i = 0; i < 2; i++)
        func_00320C30(i, 1, 0);
    settings->is_stereo = 1;
    apply_sound();
    {
        Settings *current = (Settings *)D_00496098;
        adjust_gs_display_origin(current->x, current->y);
    }
}
