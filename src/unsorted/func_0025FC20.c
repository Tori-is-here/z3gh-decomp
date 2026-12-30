#include "m2c_prelude.h"
s32 build_render_node_from_source(s32, float);
void *register_tcb(void *, void *, s32, s32, s32, void *);
M2C_UNK set_resource_translation_context(s32, s32);
extern u8 *D_00427A04;
extern u8 D_00422560[];
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern void func_0025E600();
extern void func_0025E640();

s32 func_0025FC20(s32 arg0, u8 *arg1)
{
    s32 index;
    u8 *context;
    u8 *entry;
    u8 *state;
    s32 resource;
    context = D_00427A04;
    index = *(*((s32 **)(arg1 + 0x2C)));
    entry = register_tcb(&func_0025E640, &func_0025E600, 0x3A30, 0x1000, 0x02000000, D_00422560);
    if (entry == 0) {
        return 1;
    }
    resource = *((s32 *)(context + 0x10EC));
    D_004282F8 = resource;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x04000000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    state = entry + 0x30;
    *((s32 *)state) = 0;
    *((s32 *)(state + 4)) =
        build_render_node_from_source((*((s32 **)(*((u8 **)(context + 0x10F4)) + 0x14)))[index + 0x82], 0.0f);
    return 1;
}
