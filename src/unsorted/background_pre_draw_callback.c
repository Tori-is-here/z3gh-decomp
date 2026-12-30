#include "m2c_prelude.h"
void func_00134600(s32, s32);
void func_001347C0(s32);
void func_001347D0(float, float);
void func_00134800(float, float);
void dispatch_record_word_18_when_both_0x2800_flags_set(s32);
void emit_tiled_quad_packet(s16, void *, s32, s32, s32, float);
void flush_render_packet_batch(void);
void queue_zbuf_register_update(s32, s32);
void set_render_control_flag_0x80(s32);
extern u8 D_00403810[];
extern u8 D_00403CA0[];
extern void *g_render_data_base;
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27E0[];
extern s32 D_004D27EC[];
void background_pre_draw_callback(void)
{
    u128 sp20;
    s32 index;
    u8 *p;
    u8 *count;
    u8 *record;
    if (*((s8 *)(((u8 *)g_render_data_base) + 0x89b5)) == 1) {
        return;
    }
    index = *((s32 *)(D_00403CA0 + g_scene_resource_context_clear_target[0] * 0x5C + D_004D27E0[0] * 32 + 0x20));
    record = D_00403810 + index * 20;
    dispatch_record_word_18_when_both_0x2800_flags_set(index);
    p = (u8 *)(&sp20);
    count = (u8 *)(sizeof(sp20));
    if (p != 0) {
        do {
            *p = 0;
            count--;
            p++;
        } while (count != 0);
    }
    func_00134600(0, 0);
    queue_zbuf_register_update(0, 1);
    emit_tiled_quad_packet(0x102, &sp20, -1, 0, 0, 0.0f);
    flush_render_packet_batch();
    queue_zbuf_register_update(0, 0);
    if (D_004D27EC[0] & 0x20) {
        set_render_control_flag_0x80(1);
        func_001347C0(*((s32 *)record));
        func_00134800(*((float *)(record + 4)), *((float *)(record + 8)));
        func_001347D0(*((float *)(record + 12)), *((float *)(record + 16)));
    }
}
