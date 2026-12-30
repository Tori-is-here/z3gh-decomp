#include "m2c_prelude.h"

s32 enqueue_render_graph_source_by_key();
M2C_UNK memset_00125858();
u8 *register_tcb(void (*)(), s32, s32, s32, s32, void *);
M2C_UNK set_resource_translation_context();
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00543260[];
extern u8 D_004224C0[];
extern u8 D_004224D0[];
extern void func_0025E3C0();
extern void func_0025E460();

s32 func_0025E920(s32 arg0, f32 fparg0)
{
    u8 *temp_v0;
    u8 *temp_v0_2;
    s32 temp_a0;
    u8 *temp_s1;
    s32 *temp_tbl;
    u8 *temp_s0_2;
    temp_s1 = D_00427A04;
    if (*(&D_00543260[arg0]) != 0) {
        return 0;
    }
    temp_v0 = register_tcb(&func_0025E460, 0, 0x5410, 0x1000, 0x02000000, D_004224C0);
    *(&D_00543260[arg0]) = temp_v0;
    temp_s0_2 = temp_v0 + 0x30;
    memset_00125858(temp_s0_2, 0, 0x1C);
    *((s32 *)(temp_s0_2 + 0x14)) = arg0;
    temp_a0 = *((s32 *)(temp_s1 + 0x1110));
    D_004282F8 = temp_a0;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x04010000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    temp_tbl = *((s32 **)(*((u8 **)(temp_s1 + 0x1114)) + 0x14));
    *((s32 *)(temp_s0_2 + 0x18)) =
        enqueue_render_graph_source_by_key(temp_tbl[arg0 & 1], 0x1000, 0x02000008, 0x3A30);
    *((f32 *)(temp_s0_2 + 0xC)) = fparg0;
    temp_v0_2 = register_tcb(&func_0025E3C0, 0, 0x3A30, 0x1000, 0x02000008, D_004224D0);
    *((u8 **)temp_s0_2) = temp_v0_2;
    *((u8 **)(temp_v0_2 + 0x30)) = temp_s0_2;
    return 1;
}
