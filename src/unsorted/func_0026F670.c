#include "m2c_prelude.h"

typedef struct {
    u8 reserved_00[0x1C];
    void **timelines;
} SceneTimelineOwner;

typedef struct {
    u8 reserved_000[0x24];
    SceneTimelineOwner *owner;
    u8 reserved_028[0x98];
    s32 primary_phase;
    u32 reserved_0C4;
    s32 primary_phase_time;
    u8 reserved_0CC[0x24];
    s32 first_index;
    u32 reserved_0F4;
    s32 first_frame;
    u32 reserved_0FC;
    s32 first_control;
    u8 reserved_104[0xDC];
    s32 secondary_phase;
    u32 reserved_1E4;
    s32 secondary_phase_time;
    u8 reserved_1EC[0x24];
    s32 second_index;
    u32 reserved_214;
    s32 second_frame;
} SceneMaskState;

typedef void (*TaskStep)(u8 *);
typedef struct {
    u8 reserved_00[0x1C];
    TaskStep step;
} MaskTask;

extern u8 *D_0042838C;
extern f32 D_0042803C;
extern void func_0026D430(void);
extern void func_0026D5A0(void);
extern void func_00270D30(u8 *);
extern u32 query_render_animation_mask(void *timeline, f32 frame);

void func_0026F670(u8 *task_bytes)
{
    SceneMaskState *state;
    SceneTimelineOwner *owner;
    u32 mask;
    func_0026D430();
    func_0026D5A0();

    state = (SceneMaskState *)D_0042838C;
    owner = state->owner;
    mask = ~0u;
    mask &= query_render_animation_mask(owner->timelines[state->first_index],
                                        (f32)state->first_frame * D_0042803C);
    state = (SceneMaskState *)D_0042838C;
    mask &= query_render_animation_mask(owner->timelines[state->second_index],
                                        (f32)state->second_frame * D_0042803C);
    if (mask == 0xFFu) {
        MaskTask *task = (MaskTask *)task_bytes;
        state = (SceneMaskState *)D_0042838C;
        state->primary_phase = 11;
        state->primary_phase_time = 0;
        state = (SceneMaskState *)D_0042838C;
        state->secondary_phase = 18;
        state->secondary_phase_time = 0;
        state = (SceneMaskState *)D_0042838C;
        state->first_index = 47;
        state->first_control = 0;
        state->first_frame = 0;
        task->step = func_00270D30 == 0 ? 0 : func_00270D30;
    }
}
