#include "m2c_prelude.h"

s32 func_0021E7B0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK flush_pending_render_dma_chain();
M2C_UNK set_render_dispatch_mode();
M2C_UNK set_resource_translation_context();
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_002593A0(s32 arg0)
{
    s32 temp_a0;
    unsigned int temp_a0_2;
    int temp_a0_3;
    s32 temp_a0_6;
    s32 new_var[2];
    u8 *var_s0;
    u8 *var_s3;
    var_s3 = (unsigned char *)(arg0 + 0x30);
    var_s0 = D_00427A04;
    if (((void *)func_0021E7B0(0x80000000)) != 0) {
        temp_a0 = *((s32 *)(var_s0 + 0x10EC));
        D_004282FC = 0;
        D_004282F8 = temp_a0;
        D_004282FC = 0;
        D_00428300 = 0x04000000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0, 0x04000000);
        D_00427EB8 = 0;
        set_render_dispatch_mode(1);
        var_s0 = var_s3;
        collect_and_render_records_for_node(*((s32 *)(var_s0 + 4)));
        flush_pending_render_dma_chain();
        collect_and_render_records_for_node(*((s32 *)(var_s3 + 0x18)));
        collect_and_render_records_for_node(*((s32 *)(var_s3 + 0x1C)));
        flush_pending_render_dma_chain();
        temp_a0_2 = *((s32 *)(var_s3 + 8));
        if (((void *)temp_a0_2) != 0) {
            collect_and_render_records_for_node(temp_a0_2);
        }
        temp_a0_3 = *((s32 *)(var_s3 + 0x14));
        if (((void *)temp_a0_3) != 0) {
            collect_and_render_records_for_node(temp_a0_3);
        }
        if (((void *)(*((s32 *)(var_s3 + 0x10)))) != 0) {
            collect_and_render_records_for_node(*((s32 *)(var_s3 + 0x10)));
        }
        if (*((s32 *)(var_s3 + 0xC)) != 0) {
            collect_and_render_records_for_node(*((s32 *)(var_s3 + 0xC)));
        }
        flush_pending_render_dma_chain();
        new_var[1] = 0;
        do {
            new_var[0] = 0;
            var_s0 = var_s3;
        loop_11:
            temp_a0_6 = *((s32 *)(var_s0 + 0x20));

            if (((void *)temp_a0_6) != 0) {
                collect_and_render_records_for_node(temp_a0_6);
            }
            new_var[0] += 1;
            var_s0 += 4;
            if (new_var[0] < 2) {
                goto loop_11;
            }
            new_var[1] += 1;
            var_s3 += 8;
        } while (new_var[1] < 2);
        set_render_dispatch_mode(0);
    }
}
