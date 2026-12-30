#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

M2C_UNK func_0028A030();
M2C_UNK func_0028B5D0();
void func_0028B880(void *);
s32 acquire_render_record_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern u8 D_00422E10[];
extern u8 D_00422E11[];
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_0028C930(tcb_record *);

void func_0028C780(tcb_record *record)
{
    s8 *new_var;
    f32 temp_f1;
    s16 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    u8 *temp_s0;
    temp_s0 = *((u8 **)(((u8 *)record) + 0x30));
    *((s32 *)(temp_s0 + 0x26C)) = *((s32 *)(temp_s0 + 0x26C)) + *((s32 *)(temp_s0 + 0x274));
    *((s32 *)(temp_s0 + 0x26C)) = (u16)(*((s32 *)(temp_s0 + 0x26C)));
    func_0028A030(temp_s0);
    func_0028B880(temp_s0);
    func_0028B5D0(temp_s0);
    temp_f1 = *((f32 *)(temp_s0 + 0x27C)) - D_0042803C;
    *((f32 *)(temp_s0 + 0x27C)) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    *((s16 *)(*((u8 **)(temp_s0 + 0x230)) + 0x34)) = *((s16 *)(temp_s0 + 0x25C));
    new_var = (s8 *)temp_s0;
    *(new_var + 0x263) = 0;
    temp_a0 = *((s16 *)(new_var + 0x25C));
    if (*((s16 *)(new_var + 0x25E)) != temp_a0) {
        *((s16 *)(new_var + 0x25E)) = temp_a0;
        temp_a0_2 = *((s32 *)(new_var + 4));
        D_004282F8 = temp_a0_2;
        D_00428300 = 0x7000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0_2, 0x7000);
        D_00427EB8 = 0;
        temp_a0_3 = *((s32 *)(new_var + 0x18));
        if (temp_a0_3 != 0) {
            collect_render_node_graph(temp_a0_3, 1);
        }
        *((s32 *)(new_var + 0x18)) =
            acquire_render_record_node(*((s32 *)(*((s32 *)(*((u8 **)new_var) + 0x1C)) +
                                                 D_00422E10[*((s16 *)(new_var + 0x25C)) * 2] * 4)),
                                       0.0f);
        temp_a0_4 = *((s32 *)(new_var + 0x28));
        if (temp_a0_4 != 0) {
            collect_render_node_graph(temp_a0_4, 1);
        }
        *((s32 *)(new_var + 0x28)) =
            acquire_render_record_node(*((s32 *)(*((u32 *)(*((u8 **)new_var) + 0x1C)) +
                                                 D_00422E11[*((s16 *)(new_var + 0x25C)) * 2] * 4)),
                                       0.0f);
        temp_a0_4 = *((s32 *)(new_var + 0x3C));
        if (temp_a0_4 != 0) {
            collect_render_node_graph(temp_a0_4, 1);
        }
        *((s32 *)(new_var + 0x3C)) =
            acquire_render_record_node(*((s32 *)(*((s32 *)(*((u8 **)new_var) + 0x1C)) + 0x1F8)), 0.0f);
    }
    *((s32 *)(new_var + 0x26C)) = *((s32 *)(new_var + 0x270));
    *(new_var + 0x262) = 2;
    *(new_var + 0x264) = 2;
    *((s32 *)(((u8 *)record) + 0x1C)) = (&func_0028C930 == 0) ? (0) : ((u32)(&func_0028C930));
}
