#include "m2c_prelude.h"
typedef struct Obj_0030D140_a0 Obj_0030D140_a0;
typedef struct Obj_0030D140_a0_30 Obj_0030D140_a0_30;
typedef struct RenderNode RenderNode;

/* 0x34 bytes; used by 3 functions; e.g. arg:0030D140:arg0, arg:0030D290:arg0, arg:0030D300:arg0 */
struct Obj_0030D140_a0 {
    u8 pad_0[0x1c];
    s8 * unk_1C; /* 0x1c */
    u8 pad_20[0x10];
    Obj_0030D140_a0_30 * unk_30; /* 0x30 */
};

/* 0x6C bytes; used by 3 functions; e.g. arg:0030D140:arg0>0x30, arg:0030D290:arg0>0x30, arg:0030D300:arg0>0x30 */
struct Obj_0030D140_a0_30 {
    s16 unk_0; /* 0x0 */
    s16 unk_2; /* 0x2 */
    s16 unk_4; /* 0x4 */
    u8 pad_6[0x9];
    s8 unk_F; /* 0xf */
    u8 pad_10[0x10];
    s32 unk_20; /* 0x20 */
    u8 pad_24[0x3c];
    RenderNode * unk_60; /* 0x60 */
    RenderNode * unk_64; /* 0x64 */
    s32 unk_68; /* 0x68 */
};

M2C_UNK collect_render_node_graph();
extern void func_003185F0();

void func_00318F50(Obj_0030D140_a0 *arg0)
{
    Obj_0030D140_a0_30 *temp_s0;
    u8 *temp_a0;
    s8 *var_v1;
    temp_s0 = arg0->unk_30;
    temp_s0->unk_0 = 5;
    temp_a0 = (u8 *)temp_s0->unk_68;
    if (temp_a0 != 0) {
        collect_render_node_graph(temp_a0, 1);
        temp_s0->unk_68 = 0;
    }
    var_v1 = &func_003185F0;
    arg0->unk_1C = (var_v1 == NULL) ? (NULL) : (var_v1);
}
