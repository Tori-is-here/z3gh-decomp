#include "m2c_prelude.h"

M2C_UNK func_00134600();
M2C_UNK func_002FB130();
M2C_UNK append_render_queue_record();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_0042854C;

void func_002FB580(u8 *arg0)
{
    f32 temp_f1;
    s32 temp_a0;
    s32 var_s2;
    u8 *temp_s1;
    u8 *var_s0;
    u8 *var_s1;
    s8 *new_var;
    var_s0 = *((u8 **)(arg0 + 0x30));
    new_var = (s8 *)var_s0;
    temp_f1 = *((f32 *)(new_var + 0x11C));
    if (!(temp_f1 <= 0.0f)) {
        *((f32 *)(var_s0 + 0x11C)) = temp_f1 - D_0042803C;
        temp_s1 = D_0042854C;
        flush_render_queue_records();
        func_00134600(0, 0);
        temp_a0 = *((s32 *)(temp_s1 + 0x10));
        D_004282F8 = temp_a0;
        D_00428300 = 0x5000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0, 0x5000);
        D_00427EB8 = 0;
        func_002FB130(var_s0);
        if (*((u8 *)(new_var + 0x174)) < 5) {
            var_s2 = 0;
            var_s1 = var_s0;
            for (; var_s2 < 0x24; var_s2 += 1) {
                if (*((u16 *)(var_s0 + 0x12c)) != 0xFFFF) {
                    append_render_queue_record(*((s32 *)(var_s1 + 4)));
                }
                var_s0 += 2;
                var_s1 += 4;
            }
        }
        flush_render_queue_records();
        func_00134600(0, 0);
        return;
    }
    *((f32 *)(var_s0 + 0x11C)) = 0.0f;
    if (*((u8 *)(var_s0 + 0x176)) != 0) {
        *(var_s0 + 0x174) = 6;
    } else {
        *(var_s0 + 0x174) = 7;
    }
    *((s32 *)(arg0 + 0x1C)) = 0;
}
