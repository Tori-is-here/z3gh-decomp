#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x30];
    s32 delay;
} Task;

typedef struct Viewport {
    s8 a, b, c, d;
    s16 x, y, width, height;
    u32 frame;
    u32 depth;
} Viewport;

extern f32 D_0042808C, D_00428090, D_004280AC, D_004280B0;
extern u32 D_0042809C, D_004280A0, D_00428114;
extern void func_00134600(f32 *, s32);
extern u32 func_00131520(s32, s32, s32, s32);
extern void func_00130E20(Viewport *, const f32 *);
extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void func_002D7DD0(void *, f32, f32);
extern void retire_tcb_record(Task *);

void func_002D8010(Task *task)
{
    s32 *delay = &task->delay;

    if (*delay > 0) {
        (*delay)--;
        return;
    }
    {
        Viewport viewport = {1, 0, 1, 1};
        u32 tokens;
        s32 saved;

        viewport.x = D_0042808C;
        viewport.y = D_00428090;
        viewport.width = D_004280AC;
        viewport.height = D_004280B0;
        viewport.depth = viewport.frame = D_00428114 >> 13;
        func_00134600(0, 0);
        tokens = func_00131520(0, 0, 1, 0);
        func_00130E20(&viewport, 0);
        saved = update_render_state_token_pair(2, 0x30000);
        queue_zbuf_register_update(2, 1);
        enqueue_dma_transfer(0, 1, 1, 0, 0, tokens & 0xFFFFFFF, 6, 0);
        func_002D7DD0(0, D_0042809C, D_004280A0);
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(2, saved);
        func_00130E20(0, 0);
        retire_tcb_record(task);
    }
}
