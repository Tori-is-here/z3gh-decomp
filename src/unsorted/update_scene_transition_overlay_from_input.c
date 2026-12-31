#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Overlay {
    u8 unknown_00[4];
    void *resource;
    u8 unknown_08[4];
    f32 progress;
    f32 time;
    s8 selection;
} Overlay;

extern Overlay *g_scene_transition_overlay_state;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern f32 D_004280AC;
extern f32 D_004280B0;
extern f32 D_004960D0[];
extern void func_002DB020(f32, f32 *, f32 *);
extern void emit_scene_runtime_resource_quad(void *, s32, s32, f32 *);
extern void render_scene_transition_overlay(void *, s32, f32 *, f32 *);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void reconfigure_scene_video_display_mode(s32);
extern void finish_scene_transition_overlay_phase(void *);

static inline void play_sound(s32 route, s32 id)
{
    func_00145200(route, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(route, 0, id, 0);
}

void update_scene_transition_overlay_from_input(void *task)
{
    Overlay *overlay;
    f32 center[4];
    f32 size[4];
    f32 position[4];
    f32 offset[4];
    f32 extent[4];
    s32 buttons;

    overlay = g_scene_transition_overlay_state;
    buttons = D_0058664E[0] | D_00586706[0];
    center[0] = 0.0f;
    center[1] = 40.0f;
    center[2] = 1.0f;
    center[3] = 1.0f;
    size[0] = 540.0f;
    size[1] = 256.0f;
    size[2] = 1.0f;
    size[3] = 1.0f;
    func_002DB020(g_scene_transition_overlay_state->progress, center, size);
    position[0] = D_004280AC / 2.0f;
    position[1] = D_004280B0 / 2.0f - 40.0f;
    position[2] = 80.0f;
    position[3] = 1.0f;
    emit_scene_runtime_resource_quad(g_scene_transition_overlay_state->resource, 3, 0x80000, position);
    offset[0] = 0.0f;
    offset[1] = 256.0f;
    offset[2] = 1.0f;
    offset[3] = 1.0f;
    extent[0] = 80.0f;
    extent[1] = 48.0f;
    extent[2] = 1.0f;
    extent[3] = 1.0f;
    render_scene_transition_overlay(g_scene_transition_overlay_state->resource,
                                    g_scene_transition_overlay_state->selection, offset, extent);
    if (buttons & 0x1000) {
        play_sound(0, 5);
        overlay->selection = 1;
        set_task_callback(task, finish_scene_transition_overlay_phase);
        return;
    }
    if (buttons & 0x4000) {
        play_sound(0, 3);
        if (overlay->selection == 0)
            reconfigure_scene_video_display_mode(2);
        set_task_callback(task, finish_scene_transition_overlay_phase);
        return;
    }
    if (buttons & 0x50) {
        play_sound(0, 2);
        overlay->selection++;
        overlay->selection &= 1;
    }
}
