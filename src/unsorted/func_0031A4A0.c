#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct tcb_record tcb_record;

M2C_UNK build_render_node_from_source(s32, float);
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern float D_00428304;
extern void func_0031A3A0();

extern s32 D_00428580;
extern s32 D_00428584;
extern s32 D_00428588;
void func_0031A4A0(tcb_record *record)
{
    s32 temp_a0;
    u8 *temp_s0;
    temp_a0 = *((s32 *)(((u8 *)record) + 0x34));
    temp_s0 = ((u8 *)record) + 0x30;
    D_004282F8 = temp_a0;
    D_00428300 = 0x3000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x3000);
    D_00427EB8 = 0;
    *((s32 *)(((s16 *)temp_s0) + 4)) =
        build_render_node_from_source(*(*((s32 **)(*((u8 **)temp_s0) + 0x14))), 0.0f);
    *((s32 *)(temp_s0 + 0xC)) = 0;
    D_00428580 = 0;
    D_00428584 = 0;
    D_00428588 = 0;
    set_task_callback(record, func_0031A3A0);
}
