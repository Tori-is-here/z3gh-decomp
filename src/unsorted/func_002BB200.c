#include "m2c_prelude.h"
#include "task_callback.h"

s32 query_render_animation_mask(s32 a, f32 b);
void retire_tcb_record(s32);
extern void func_002BB300();
extern f32 D_0042803C;
extern u8 *g_mode_reset_word_004284C8;

void func_002BB200(u8 *arg0)
{
    s32 *p30 = (s32 *)(arg0 + 0x30);
    u8 *t = g_mode_reset_word_004284C8 + *p30 * 0x1CC;
    u8 *slot = t + 0x44;
    s32 *v;
    s32 i;
    if (query_render_animation_mask(
            (*((s32 **)(*((u8 **)(g_mode_reset_word_004284C8 + 0x10)) + 0x1C)))[*((s32 *)(t + 0x120))],
            *((s32 *)(t + 0x128)) * D_0042803C) == 0xFF) {
        *((s32 *)(slot + 0xC)) = 9;
        if (*((s32 *)(slot + 0x14)) != 0) {
            set_task_callback(arg0, func_002BB300);
        } else {
            i = 0;
            v = (s32 *)(g_mode_reset_word_004284C8 + *p30 * 8 + 0x18);
            do {
                retire_tcb_record(*v);
                i++;
                *v = 0;
                v++;
            } while (i < 2);
        }
    }
}
