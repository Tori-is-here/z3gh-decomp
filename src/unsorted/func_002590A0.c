#include "m2c_prelude.h"

s32 func_0021E7B0();
void collect_and_render_records_for_node(s32);
void flush_pending_render_dma_chain(void);
void set_render_dispatch_mode(s32);
void set_resource_translation_context(s32, s32);
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_002590A0(s32 arg0)
{
    u8 *t1 = D_00427A04;
    s32 *s0 = (s32 *)(arg0 + 0x30);
    s32 i;
    s32 j;
    s32 *row;
    s32 *p;
    s32 a;
    if (func_0021E7B0(0x80000000) == 0) {
        return;
    }
    a = *((s32 *)(t1 + 0x10EC));
    D_004282F8 = a;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x04000000);
    D_00427EB8 = 0;
    set_render_dispatch_mode(1);
    collect_and_render_records_for_node(s0[1]);
    flush_pending_render_dma_chain();
    if (((void *)s0[6]) != 0)
        collect_and_render_records_for_node(s0[6]);
    if (s0[7] != 0)
        collect_and_render_records_for_node(s0[7]);
    flush_pending_render_dma_chain();
    for (i = 0, row = s0; i < 2; i++) {
        for (j = 0, p = row; j < 2; j++) {
            if (((void *)p[8]) != 0)
                collect_and_render_records_for_node(p[8]);
            p++;
        }

        row += 2;
    }

    flush_pending_render_dma_chain();
    if (((void *)s0[12]) != 0)
        collect_and_render_records_for_node(s0[12]);
    if (s0[13] != 0)
        collect_and_render_records_for_node(s0[13]);
    set_render_dispatch_mode(0);
}
