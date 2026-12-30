#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 v[4]; } Vector;
typedef struct Work { Vector position; Vector direction; u8 *textures; void *descriptor; s32 flags; } Work;
typedef struct Task { u8 unknown_00[0x10]; u8 *effect; u8 unknown_14[0xC]; Work work; } Task;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void set_descriptor_context_pointer(void *);
extern void func_0020C350(void *, void *, void *);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void pop_vu_register_states(u32);
extern void func_0020C300(void);
void func_002144D0(Task *task)
{
    Vector up = {0.0f, 1.0f, 0.0f, 1.0f};
    Vector side;
    Work *work = &task->work;
    if (task->effect != 0) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        if (work->textures != 0)
            set_resource_translation_context(work->textures, work->flags);
        if (work->descriptor != 0)
            set_descriptor_context_pointer(work->descriptor);
        vu_cross(&side, &up, &work->direction);
        func_0020C350(work, &up, &side);
        dispatch_descriptor_record_phase_callbacks(task->effect);
        pop_vu_register_states(1);
        func_0020C300();
    }
}
