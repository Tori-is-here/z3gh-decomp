#include "m2c_prelude.h"

M2C_UNK func_00134600();
M2C_UNK func_002FB130();
s32 acquire_render_record_node(s32, f32);
M2C_UNK append_render_queue_record();
M2C_UNK collect_render_node_graph();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_0042854C;
extern void func_002FBD40();

static inline M2C_UNK *pick_cb(M2C_UNK *f)
{
  if (f == 0)
  {
    return 0;
  }
  return f;
}

void func_002FCAF0(u8 *arg0)
{
    f32 temp_f1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s8 *new_var;
    int var_s2;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s3;
    u8 *var_s1;
    u8 *var_s0;
    temp_s3 = *((u8 **)(arg0 + 0x30));
    temp_s0 = D_0042854C;
    flush_render_queue_records();
    func_00134600(0, 0);
    temp_a0 = *((s32 *)(temp_s0 + 0x10));
    D_004282F8 = temp_a0;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x5000);
    D_00427EB8 = 0;
    func_002FB130(temp_s3);
    var_s2 = 0;
    new_var = temp_s3;
    if (*((u8 *)(temp_s3 + 0x174)) < 5) {
        var_s1 = temp_s3;
        var_s0 = temp_s3;
        do {
            if (*((u16 *)(var_s1 + 0x12c)) != 0xFFFF) {
                append_render_queue_record(*((s32 *)(var_s0 + 4)));
            }
            var_s2 += 1;
            var_s1 += 2;
            var_s0 += 4;
        } while (var_s2 < 0x24);
    }
    flush_render_queue_records();
    func_00134600(0, 0);
    temp_f1 = *((f32 *)(temp_s3 + 0x11c)) - D_0042803C;
    *((f32 *)(new_var + 0x11c)) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    temp_s0_2 = D_0042854C;
    temp_a0_2 = *((s32 *)(temp_s0_2 + 0x10));
    D_004282F8 = temp_a0_2;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0_2, 0x5000);
    D_00427EB8 = 0;
    temp_a0_3 = *((s32 *)(new_var + 0x98));
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 1);
    }
    *((s32 *)(new_var + 0x98)) =
        acquire_render_record_node(*((s32 *)(*((u8 **)(*((u8 **)(temp_s0_2 + 0xC)) + 0x1C)) + 0x108)), 0.0f);
    temp_a0_4 = *((s32 *)(new_var + 0x9C));
    if (temp_a0_4 != 0) {
        collect_render_node_graph(temp_a0_4, 1);
    }
    *((s32 *)(new_var + 0x9C)) =
        acquire_render_record_node(*((s32 *)(*((u8 **)(*((u8 **)(temp_s0_2 + 0xC)) + 0x1C)) + 0x10)), 0.0f);
    *(new_var + 0x174) = 2U;
    ((struct {
        u8 pad[0x1C];
        M2C_UNK *cb;
    } *)arg0)
        ->cb = pick_cb(&func_002FBD40);
}
