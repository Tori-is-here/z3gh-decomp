#include "m2c_prelude.h"
#include "vu_inline.h"
M2C_UNK func_0020C4E0();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_state_token_pair();
extern s32 D_00427918;
extern u8 *D_00427D24;
extern s32 D_00427EB8;

void func_002C6F00(s32 arg0)
{
    s32 saved;
    s32 context;
    s32 p;
    saved = D_00427918;
    queue_zbuf_register_update(2, 1);
    push_vu_register_state(*((s32 *)(arg0 + 0x30)) + 0x1A0);
    D_00427EB8 = 0;
    context = *((s32 *)(D_00427D24 + 0xD0));
    if (context != 0) {
        set_resource_translation_context(context, *((s32 *)(D_00427D24 + 0xD8)));
    }
    for (p = 0; p < 8; p++) {
        push_vu_register_state(0);
        if (*((s32 *)(D_00427D24 + p * 4 + 0x160)) != 0) {
            vu_translate(D_00427D24 + p * 0x10 + 0xE0);
            func_0020C4E0(0);
            dispatch_descriptor_record_phase_callbacks(*((s32 *)(D_00427D24 + p * 4 + 0x160)));
        }
        pop_vu_register_states(1);
    }

    pop_vu_register_states(1);
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(0, saved);
}
