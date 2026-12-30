#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00228E60();
M2C_UNK func_00229210();
M2C_UNK func_00229640();
M2C_UNK func_00229820();
M2C_UNK retire_tcb_record();
extern u8 *D_00427A04;
extern f32 D_00428304;
extern s32 D_old_0058BAE0[];
extern M2C_UNK D_00541870[];
extern s8 D_00541876[];
extern s32 D_00541880[];
extern void func_00227E90();

typedef struct {
    s8 pad_0[0x10B0];
    s32 unk_10B0;
    s8 pad_10B4[0xC8];
    u8 *unk_117C;
} S_temp_s0_2;

void func_00227240(u8 *arg0)
{
    u8 *base_fdfc;
    u8 **new_var4;
    M2C_UNK *var_v1;
    f32 temp_f1;
    u8 *temp_a0;
    u8 *temp_s0;
    S_temp_s0_2 *temp_s0_2;
    u8 *temp_v1;
    u8 *new_var;
    base_fdfc = D_00427A04;
    var_v1 = base_fdfc;
    temp_s0 = arg0 + 0x30;
    temp_a0 = ((s8 *)arg0) + 0x30;
    func_00228E60(temp_s0);
    arg0 = (s8 *)arg0;
    if (*((s32 *)(((s8 *)var_v1) + 0x10B0)) & 2) {
        set_task_callback((void *)arg0, func_00227E90);
        return;
        return;
    }
    func_00229640(&(*D_00541870));
    func_00229210();
    if (*D_00541880 == 0) {
        if (*D_00541876 != 0) {
            *((f32 *)(((s8 *)temp_s0) + 0x20)) = (f32)(*((f32 *)(((s8 *)temp_s0) + 0x20)) + D_00428304);
        } else {
            *((f32 *)(((s8 *)temp_s0) + 0x20)) = 0.0f;
        }
        return;
    }
    temp_f1 = *((f32 *)(((s8 *)temp_s0) + 0x1C)) + D_00428304;
    *((f32 *)(((s8 *)temp_s0) + 0x1C)) = temp_f1;
    if (!(temp_f1 < 8.0f)) {
        retire_tcb_record(*((u8 **)temp_a0));
        retire_tcb_record(arg0);
        *((s32 *)(((s8 *)var_v1) + 0x117C)) = 0;
        func_00229820();
    }
}
