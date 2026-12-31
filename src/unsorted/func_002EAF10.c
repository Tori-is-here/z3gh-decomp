#include "m2c_prelude.h"

typedef struct Player {
    s8 character;
    s8 costume;
    s8 capsules[8];
} Player;

typedef struct Settings {
    s16 unknown_00[3];
    Player players[2];
    u8 unknown_1A[4];
    s16 screen_x;
    s16 screen_y;
    u8 unknown_22[0xA];
    s16 brightness;
    u8 unknown_2E[2];
    s32 stereo;
    f32 music;
    f32 unknown_38;
    f32 effects;
    s8 unknown_40;
    s8 language;
} Settings;

extern const char D_00426A90[], D_00426AB0[], D_00426AD0[], D_00426AF0[];
extern u8 D_00496098[], D_0046A5B0[];
extern s8 D_0040FD60[][8];
extern s16 D_004960C4[];
extern s8 D_004960D9[];
extern void *memcpy(void *, const void *, u32);
extern void func_00320C30(s32, u32, s32);
extern void store_render_scalar_scaled_by_255(f32);
extern void adjust_gs_display_origin(s32, s32);
extern void set_audio_route_gain(s32, f32);
extern s32 func_00161300(s32);
extern s32 call_sif_rpc_operation_0x1c(s32);
extern void *queue_file_category_path(s32, const char *, s32);
extern void begin_fade_increment_with_callbacks(s32, void *, s32);

static inline void set_capsules(u8 *save, s32 index, s8 *capsules)
{
    memcpy(save + index * 10 + 0x2BAD4, capsules, 8);
}

static inline void apply_brightness(void)
{
    store_render_scalar_scaled_by_255(D_004960C4[0]);
}

static inline void apply_origin(void)
{
    Settings *settings = (Settings *)D_00496098;

    adjust_gs_display_origin(settings->screen_x, settings->screen_y);
}

static inline void apply_volume(void)
{
    Settings *settings = (Settings *)D_00496098;
    s32 i;

    set_audio_route_gain(0, settings->music);
    for (i = 1; i < 4; i++)
        set_audio_route_gain(i, settings->effects);
    if (settings->stereo == 0) {
        func_00161300(1);
        call_sif_rpc_operation_0x1c(0);
    } else {
        func_00161300(0);
        call_sif_rpc_operation_0x1c(1);
    }
}

static inline void load_language(s32 language)
{
    const char *first[2] = {D_00426A90, D_00426AB0};
    const char *second[2] = {D_00426AD0, D_00426AF0};

    if (language < 0 || language > 1)
        language = 1;
    D_004960D9[0] = language;
    queue_file_category_path(2, first[language], 0);
    queue_file_category_path(3, second[language], 1);
}

void func_002EAF10(void *callback)
{
    Settings *settings = (Settings *)D_00496098;
    u8 *save = D_0046A5B0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (settings->players[i].character != 2)
            set_capsules(save, i, D_0040FD60[settings->players[i].character]);
        else
            set_capsules(save, i, settings->players[i].capsules);
        func_00320C30(i, 1, settings->players[i].costume);
    }
    apply_brightness();
    apply_origin();
    apply_volume();
    load_language(D_004960D9[0]);
    begin_fade_increment_with_callbacks(-1, callback, 0);
}
