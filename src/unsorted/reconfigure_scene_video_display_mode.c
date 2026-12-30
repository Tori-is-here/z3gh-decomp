#include "m2c_prelude.h"
#include "gs_display_mode.h"
extern f32 D_0042803C;
extern f32 D_004D3468[], D_004D346C[];
extern void shutdown_sofdec_playback_system(void);
extern void apply_gs_display_configuration(GsDisplayOutputConfiguration *);
extern void set_render_animation_time_scale(f32);
extern void func_00142F40(void);
extern void func_00101190(void *);
extern void func_00148840();
typedef struct Config { s8 b0, b1, b2, b3, b4, b5; s16 h6, h8, hA, hC, hE; s32 w10; s16 h14, h16; s32 w18, w1C; s8 b20, b21, b22, b23, b24; s16 width, height; } Config;
void reconfigure_scene_video_display_mode(s32 mode)
{
    Config config = {2, 0, 0, 0, 1, 1, 512, 448, 600, 450, 128, 0x80000, 64, 64, 128, 128, 1, 0, 1, 0, 0, 512, 448};

    switch (mode) {
    case 0:
        break;
    case 1:
        config.b0 = 3;
        config.height = 0x200;
        break;
    case 2:
        config.b0 = 0x50;
        config.b22 = 0;
        config.width = 0x280;
        break;
    }
    shutdown_sofdec_playback_system();
    apply_gs_display_configuration((GsDisplayOutputConfiguration *)&config);
    *D_004D3468 = D_0042803C;
    *D_004D346C = D_0042803C / 60.0f;
    set_render_animation_time_scale(D_0042803C);
    func_00142F40();
    func_00101190(func_00148840);
}
