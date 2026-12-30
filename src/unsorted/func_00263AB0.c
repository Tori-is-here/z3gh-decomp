#include "m2c_prelude.h"

M2C_UNK func_0020C300();
M2C_UNK func_0020C3C0();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK set_descriptor_context_pointer();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_00428340;
extern M2C_UNK D_00543410[];
extern M2C_UNK D_00543450[];
extern M2C_UNK D_00543490[];
extern M2C_UNK D_005434D0[];

s32 func_00263AB0(void *arg0, u8 *arg1)
{
    u8 *temp_a0;
    s32 temp_a0_2;
    u8 *temp_s1;
    s32 temp_s0;
    temp_s0 = *M2C_FIELD(arg1, s32 **, 0x2C) * 4;
    temp_s1 = (u8 *)(*((s32 *)(((u8 *)D_00543410) + temp_s0)));
    if (D_00428340 != 0) {
        return 1;
    }
    if (temp_s1 != 0) {
        func_0020C3C0(0);
        D_00427EB8 = 0;
        temp_a0 = (u8 *)(*((s32 *)(((u8 *)D_00543450) + temp_s0)));
        if (temp_a0 != 0) {
            set_resource_translation_context(temp_a0, *((s32 *)(((u8 *)D_005434D0) + temp_s0)));
        }
        temp_a0_2 = *((s32 *)(((u8 *)D_00543490) + temp_s0));
        if (temp_a0_2 != 0) {
            set_descriptor_context_pointer(temp_a0_2);
        }
        dispatch_descriptor_record_phase_callbacks(temp_s1);
        func_0020C300();
    }
    return 1;
}
