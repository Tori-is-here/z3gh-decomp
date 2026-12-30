#include "dialog_tcb.h"
#include "tcb_scheduler.h"
#include "task_callback.h"

M2C_UNK func_00134600();
s64 func_00282AF0();
M2C_UNK func_002831D0();
M2C_UNK func_002C89D0();
void advance_render_animation_node(s32 node, float step);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_002CA860(tcb_record *);

void func_002CA1A0(u8 *arg0)
{
    s8 *new_var2;
    s8 *new_var;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 new_var4;
    u8 temp_v1;
    u8 *temp_s0;
    u8 *temp_v0;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    temp_a0 = *((s32 *)(temp_s0 + 4));
    D_004282F8 = temp_a0;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x2000);
    new_var2 = temp_s0;
    D_00427EB8 = 0;
    temp_a0_2 = *((s32 *)(new_var2 + 4));
    D_004282F8 = temp_a0_2;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0_2, 0x2000);
    D_00427EB8 = 0;
    new_var4 = *((s32 *)(new_var2 + 8));
    if (*((s32 *)(new_var2 + 8)) != 0) {
        advance_render_animation_node(new_var4, 1.0f);
        collect_render_queue_records(new_var4);
    }
    func_002C89D0(temp_s0);
    flush_render_queue_records();
    new_var = temp_s0;
    func_00134600(0, 0);
    if (func_00282AF0(*((u8 **)(new_var + 0xA0))) << 0x38 >> 0x38 < 8) {
        return;
    }
    func_002831D0(*((u8 **)(new_var + 0xA0)));
    *((u8 **)(new_var2 + 0xA0)) = 0;
    temp_v0 = new_var2 + 0xc7;
    *(new_var + 0xc7) = *temp_v0 - 1;
    temp_v0 = (u8 *)(*((u8 *)(new_var + 0xc7)) * 0xC);
    temp_v0 += (s32)temp_s0;
    temp_a0_3 = *((s32 *)(((s8 *)temp_v0) + 0x44));
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 1);
        *((s32 *)(((s8 *)temp_v0) + 0x44)) = 0;
    }
    temp_v1 = *(new_var + 0xc7);
    *((u8 **)(new_var + 0xA0)) = func_00283360(3, 134, temp_v1 + 1 & 0xFF, temp_v1,
                                              *(((u8 *)(temp_v1 * 2)) + ((s32)temp_s0) + 0xc8), 0, 0, 3);
    *(temp_s0 + 0xc4) = 0xB;
    *((s32 *)(new_var2 + 0xd8)) = 0x42700000;
    set_task_callback(arg0, func_002CA860);
}
