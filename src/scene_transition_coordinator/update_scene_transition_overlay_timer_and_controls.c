#include "m2c_prelude.h"
#include "scene_transition_state.h"
#include "scene_runtime_quad_draw.h"
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_002DB020(f32, f32[4], f32[4]);
extern void reconfigure_scene_video_display_mode(s32);
extern void render_scene_transition_overlay(const void *, s32, const f32 *, const f32 *);
extern void set_gs_overlay_level(f32);
extern void finish_scene_transition_overlay_alternate_phase(void *);
extern s8 D_00428074;
extern f32 D_004280AC, D_004280B0;
extern u16 D_0058664C[], D_0058664E[], D_00586652[];
extern u16 D_00586704[], D_00586706[], D_0058670A[];
extern f32 D_004960D0[];
extern f32 D_0042803C;
void update_scene_transition_overlay_timer_and_controls(void *task_context)
{
    SceneTransitionTaskCallbackSlot *task = task_context;
    volatile SceneTransitionOverlayState *state = g_scene_transition_overlay_state;
    s32 primary = D_0058664E[0] | D_00586706[0];
    f32 transition[4];
    f32 resource[4];
    f32 position[4];
    f32 offset[4];
    f32 size[4];
    volatile SceneTransitionOverlayState *overlay;
    SceneTransitionTaskCallback callback;
    s8 level;
    state->elapsed_time += D_0042803C;
    transition[0] = 0.0f;
    transition[1] = 40.0f;
    transition[2] = 1.0f;
    transition[3] = 1.0f;
    resource[0] = 540.0f;
    resource[1] = 178.0f;
    resource[2] = 1.0f;
    resource[3] = 1.0f;
    func_002DB020(g_scene_transition_overlay_state->transition_progress, transition, resource);
    {
        f32 height = D_004280B0 / 2.0f;
        f32 width = D_004280AC / 2.0f;
        f32 y = height - 30.0f;
        position[0] = width;
        position[1] = y;
        position[2] = 80.0f;
        position[3] = 1.0f;
        emit_scene_runtime_resource_quad(g_scene_transition_overlay_state->resource_header, 4, 0x80000,
                                         position);
    }
    offset[1] = 256.0f;
    offset[0] = 0.0f;
    size[0] = 80.0f;
    offset[2] = 1.0f;
    size[1] = 48.0f;
    offset[3] = 1.0f;
    size[2] = 1.0f;
    size[3] = 1.0f;
    overlay = g_scene_transition_overlay_state;
    {
        s32 selection = overlay->vertical_selection;
        render_scene_transition_overlay(overlay->resource_header, selection, offset, size);
    }
    if (!(state->elapsed_time < 9e+02f)) {
        state->elapsed_time = 0.0f;
        state->vertical_selection = 1;
        reconfigure_scene_video_display_mode(0);
        set_gs_overlay_level(1.0f);
        callback = finish_scene_transition_overlay_alternate_phase;
        task->callback = (callback == 0) ? (0) : (callback);
        return;
    }
    if (primary & 0x1000) {
        do {
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(0, 0, 5, 0);
        } while (0);
        state->elapsed_time = 0.0f;
        state->vertical_selection = 1;
        reconfigure_scene_video_display_mode(0);
        set_gs_overlay_level(1.0f);
        callback = finish_scene_transition_overlay_alternate_phase;
        task->callback = (callback == 0) ? (0) : (callback);
        return;
    }
    if (primary & 0x4000) {
        do {
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(0, 0, 3, 0);
        } while (0);
        state->elapsed_time = 0.0f;
        if (state->vertical_selection) {
            reconfigure_scene_video_display_mode(0);
            set_gs_overlay_level(1.0f);
        }
        callback = finish_scene_transition_overlay_alternate_phase;
        task->callback = (callback == 0) ? (0) : (callback);
        return;
    }
    if (primary & 0x50) {
        do {
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(0, 0, 2, 0);
        } while (0);
        state->vertical_selection++;
        state->vertical_selection &= 1;
    }
    if ((D_0058664C[0] | D_00586704[0]) & 0x400) {
        switch ((D_00586652[0] | D_0058670A[0]) & 0xA00) {
        case 0x800:
            level = state->overlay_level;
            if (level != 100) {
                state->overlay_level = level + 5;
                if (state->overlay_level > 100)
                    state->overlay_level = 100;
                set_gs_overlay_level(0.01f * state->overlay_level);
                state->elapsed_time = 0.0f;
            }
            break;

        case 0x200:
            level = state->overlay_level;
            if (level != 0) {
                state->overlay_level = level - 5;
                if (state->overlay_level < 0)
                    state->overlay_level = 0;
                set_gs_overlay_level(0.01f * state->overlay_level);
                state->elapsed_time = 0.0f;
            }
            break;
        }
    }
}
