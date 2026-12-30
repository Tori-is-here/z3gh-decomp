#include "m2c_prelude.h"
typedef struct Obj_002B5A40_a0 Obj_002B5A40_a0;
typedef struct Obj_002B5A40_a0_30 Obj_002B5A40_a0_30;

/* 0x34 bytes; used by 1 functions; e.g. arg:002B5A40:arg0 */
struct Obj_002B5A40_a0 {
    u8 pad_0[0x30];
    Obj_002B5A40_a0_30 * unk_30; /* 0x30 */
};

/* 0x18 bytes; used by 1 functions; e.g. arg:002B5A40:arg0>0x30 */
struct Obj_002B5A40_a0_30 {
    u8 pad_0[0x8];
    f32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
};

s32 func_00230260();
M2C_UNK func_002BCB20();
M2C_UNK func_002BD060();
M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *g_mode_reset_word_004284D4;

typedef struct { s32 first; s32 second; } TaskPair;
void func_002BD230(Obj_002B5A40_a0 *arg0)
{
    Obj_002B5A40_a0_30 *temp_s0;
    f32 temp_f1;
    TaskPair *temp_s1;
    temp_s0 = arg0->unk_30;
    temp_s1 = (TaskPair *)g_mode_reset_word_004284D4;
    func_002BD060(arg0->unk_30);
    func_002BCB20();
    temp_f1 = temp_s0->unk_8 - 0.2f;
    temp_s0->unk_8 = temp_f1;
    if (temp_f1 < 0.0f) {
        temp_s0->unk_8 = 0.0f;
    }
    if (func_00230260(temp_s0->unk_C) != 0xFF) {
        return;
    }
    if (((u8 *)temp_s0->unk_C) != 0) {
        collect_render_node_graph(temp_s0->unk_C, 1);
    }
    if (((u8 *)temp_s0->unk_10) != 0) {
        collect_render_node_graph(temp_s0->unk_10, 1);
    }
    if (temp_s0->unk_14 != 0) {
        collect_render_node_graph(temp_s0->unk_14, 1);
    }
    release_pool_block(temp_s0);
    retire_tcb_record(temp_s1->first);
    retire_tcb_record(temp_s1->second);
    temp_s1->first = 0;
    temp_s1->second = 0;
}
