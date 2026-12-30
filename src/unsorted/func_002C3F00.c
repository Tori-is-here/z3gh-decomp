#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_00230260();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
extern void *g_mode_reset_word_004284DC;
extern void func_002C4100();

void func_002C3F00(void *arg0)
{
    if (func_00230260(M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0x1C0)) == 0xFF) {
        if (((u8 *)M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0x1C0)) != 0) {
            collect_render_node_graph(M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0x1C0), 1);
            M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0x1C0) = 0;
        }
        if (((u8 *)M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0xA8)) != 0) {
            retire_tcb_record(M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0xA8));
            M2C_FIELD(g_mode_reset_word_004284DC, s32 *, 0xA8) = 0;
        }
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_002C4100);
    } else {
        return;
    }
}
