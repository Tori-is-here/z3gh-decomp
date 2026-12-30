#include "m2c_prelude.h"
typedef struct Character Character;
typedef struct CharacterMetaControl CharacterMetaControl;
typedef struct EnqueueRenderGraph EnqueueRenderGraph;
typedef struct Obj_002F1300_a0 Obj_002F1300_a0;
typedef struct Obj_002F1300_a0_30 Obj_002F1300_a0_30;
typedef struct Obj_002F4A70_a0 Obj_002F4A70_a0;
typedef struct RenderNode RenderNode;
typedef struct RenderNode_28 RenderNode_28;
typedef struct RenderNode_2C RenderNode_2C;
typedef struct RenderNode_30 RenderNode_30;
typedef struct Tcb Tcb;
typedef struct Tcb_18 Tcb_18;

/* 0x34 bytes; used by 1 functions; e.g. arg:002F1300:arg0 */
struct Obj_002F1300_a0 {
    u8 pad_0[0x1c];
    void (*unk_1C)(); /* 0x1c */
    u8 pad_20[0x10];
    Obj_002F1300_a0_30 * unk_30; /* 0x30 */
};

/* 0x174 bytes; used by 1 functions; e.g. arg:002F1300:arg0>0x30 */
struct Obj_002F1300_a0_30 {
    RenderNode * unk_0; /* 0x0 */
    s32 unk_4[0x24];
    u8 pad_94[0x4];
    s32 unk_98; /* 0x98 */
    s32 unk_9C; /* 0x9c */
    u8 pad_A0[0x74];
    Obj_002F4A70_a0 * unk_114; /* 0x114 */
    Tcb * unk_118; /* 0x118 */
    s32 unk_11c; /* 0x11c */
    u8 pad_120[0xC];
    u16 unk_12c[0x24];
    u8 unk_174; /* 0x174 */
    u8 pad_175[0x1];
    u8 unk_176; /* 0x176 */
    u8 pad_177[0x1];
};

/* 0x34 bytes; used by 18 functions; e.g. arg:0021BEA0:arg0, arg:0022C560:arg0, arg:00259CC0:arg0 */
struct RenderNode {
    s8 * unk_0; /* 0x0 */
    u8 pad_4[0x4];
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    f32 unk_10; /* 0x10 */
    u8 pad_14[0x14];
    RenderNode_28 * unk_28; /* 0x28 */
    RenderNode_2C * unk_2C; /* 0x2c */
    RenderNode_30 * unk_30; /* 0x30 */
};

/* 0x60 bytes; used by 93 functions; e.g. ret:00144FC0, ret:0014DAD0, ret:0027E2D0 */
struct Tcb {
    CharacterMetaControl * unk_0; /* 0x0 */
    f32 unk_4; /* 0x4 */
    f32 unk_8; /* 0x8 */
    f32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
    Tcb_18 * unk_18; /* 0x18 */
    s8 * unk_1C; /* 0x1c */
    u8 pad_20[0x10];
    s32 unk_30; /* 0x30 */
    s32 unk_34; /* 0x34 */
    s8 * unk_38; /* 0x38 */
    Character * unk_3C; /* 0x3c */
    s32 unk_40; /* 0x40 */
    s32 unk_44; /* 0x44 */
    EnqueueRenderGraph * unk_48; /* 0x48 */
    s32 unk_4C; /* 0x4c */
    s32 unk_50; /* 0x50 */
    s32 unk_54; /* 0x54 */
    u8 pad_58[0x4];
    s32 unk_5C; /* 0x5c */
};

M2C_UNK func_00134600();
M2C_UNK func_002C5530();
M2C_UNK func_002C7D60();
M2C_UNK func_002FB130();
Tcb * func_002FED80();
s32 func_002FF800();
s64 func_002FF810();
M2C_UNK func_002FF820();
M2C_UNK append_render_queue_record();
RenderNode * build_render_node_from_source(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_0042854C;
extern void func_002FB580();
extern void func_002FB6A0();

static inline void set_func(Obj_002F1300_a0 *obj, void (*fn)())
{
  void (*f)() = fn;
  if (!f) f = 0;
  obj->unk_1C = f;
}

void func_002FB8B0(Obj_002F1300_a0 *arg0)
{
    Obj_002F1300_a0_30 *temp_s0_2;
    Obj_002F1300_a0_30 *temp_s1;
    Obj_002F1300_a0_30 *temp_s3;
    RenderNode *temp_a0_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 var_s2;
    s8 *var_v1;
    u8 *temp_s0;
    u8 *temp_s0_3;
    temp_s3 = arg0->unk_30;
    temp_s0 = D_0042854C;
    flush_render_queue_records();
    func_00134600(0, 0);
    temp_a0 = *((s32 *)(((s8 *)temp_s0) + 0x10));
    D_004282F8 = temp_a0;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x5000);
    D_00427EB8 = 0;
    func_002FB130(temp_s3);
    if (temp_s3->unk_174 < 5) {
        for (var_s2 = 0; var_s2 < 0x24; var_s2++) {
            if (temp_s3->unk_12c[var_s2] != 0xFFFF) {
                append_render_queue_record(temp_s3->unk_4[var_s2]);
            }
        }
    }
    flush_render_queue_records();
    func_00134600(0, 0);
    if (((s64)(func_002FF810(temp_s3->unk_114) << 0x30)) >> 0x30 != 4) {
        return;
    }
    temp_s3->unk_11c = 0x41A00000;
    temp_s3->unk_176 = !func_002FF800(temp_s3->unk_114);
    temp_s3->unk_174 = 5;
    func_002FF820(temp_s3->unk_114);
    temp_s3->unk_114 = 0;
    if (((void *)temp_s3->unk_176) != 0) {
        temp_s0_2 = arg0->unk_30;
        temp_s0_2->unk_118 = func_002FED80();
        set_func(arg0, func_002FB6A0);
        return;
    } else {
        temp_s0_3 = D_0042854C;
        temp_s1 = arg0->unk_30;
        temp_a0_2 = *((s32 *)(temp_s0_3 + 0x10));
        D_004282F8 = temp_a0_2;
        D_00428300 = 0x5000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0_2, 0x5000);
        D_00427EB8 = 0;
        temp_a0_3 = temp_s1->unk_0;
        if (temp_a0_3 != 0) {
            collect_render_node_graph(temp_a0_3, 1);
        }
        temp_s1->unk_0 =
            build_render_node_from_source((*((s32 **)(*((u8 **)(temp_s0_3 + 0xC)) + 0x14)))[1], 0.0f);
        temp_a0_4 = temp_s1->unk_98;
        if (((void *)temp_a0_4) != 0) {
            collect_render_node_graph(temp_a0_4, 1);
            temp_s1->unk_98 = 0;
        }
        temp_a0_5 = temp_s1->unk_9C;
        if (temp_a0_5 != 0) {
            collect_render_node_graph(temp_a0_5, 1);
            temp_s1->unk_9C = 0;
        }
        func_002C5530();
        func_002C7D60();
        var_v1 = (s8 *)(&func_002FB580);
        if (var_v1 == 0)
            var_v1 = 0;
        else
            var_v1 = (s8 *)(&func_002FB580);
        arg0->unk_1C = (void (*)())var_v1;
    }
}
