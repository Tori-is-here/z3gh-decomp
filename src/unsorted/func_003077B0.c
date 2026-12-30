#include "m2c_prelude.h"

M2C_UNK func_0020C160();
s32 func_002896B0();
void func_002A4390(void *, float);
void func_002A47A0(void *, s32, float, float, s32);
M2C_UNK func_002A4CE0();
s32 func_002A4EB0();
void func_00305CD0(void);
s32 create_ordered_resource_record_with_children();
M2C_UNK dispatch_registered_resource_format();
extern M2C_UNK D_00411EB0[];
extern u8 **D_00428554;
extern void func_00307660();
typedef struct { u8 pad[0x1C]; s32 cb; } Obj;

void func_003077B0(u8 *arg0)
{
    M2C_UNK *var_v0;
    s32 var_a2;
    u8 **temp_a0_2;
    u8 **var_a1;
    u8 *temp_s1;
    var_a1 = D_00428554;
    for (var_a2 = 0; var_a2 < 9; var_a2++, var_a1++) {
        if (*var_a1 != 0 && *((s16 *)(*var_a1 + 4)) != 3) {
            return;
        }
    }

    if (func_002896B0() != 1) {
        return;
    }
    if (*((u8 ***)(((s8 *)D_00428554) + 0x74)) != 0) {
        if (func_002A4EB0(*((u8 ***)(((s8 *)D_00428554) + 0x74))) == 0) {
            return;
        }
        func_002A4CE0(*((u8 ***)(((s8 *)D_00428554) + 0x74)));
        temp_a0_2 = *((u8 ***)(((s8 *)D_00428554) + 0x74));
        func_002A47A0(temp_a0_2, *((s32 *)(*temp_a0_2 + 0xC)), 1.0f, 0.0f, 1);
        func_002A4390(*((u8 ***)(((s8 *)D_00428554) + 0x74)), 1.0f);
    }
    *((s32 *)(((s8 *)D_00428554) + 0x34)) = *((s32 *)(*((u8 **)(((s8 *)D_00428554) + 8)) + 0x54));
    dispatch_registered_resource_format(*((s32 *)(((s8 *)D_00428554) + 0x34)));
    *((s32 *)(((s8 *)D_00428554) + 0x28)) = *((s32 *)(*((u8 **)(((s8 *)D_00428554) + 0xC)) + 0x54));
    dispatch_registered_resource_format(*((s32 *)(((s8 *)D_00428554) + 0x28)));
    *((s32 *)(((s8 *)D_00428554) + 0x2C)) = *((s32 *)(*((u8 **)(((s8 *)D_00428554) + 0x10)) + 0x54));
    dispatch_registered_resource_format(*((s32 *)(((s8 *)D_00428554) + 0x2C)));
    *((s32 *)(((s8 *)D_00428554) + 0x38)) = *((s32 *)(*((u8 **)(((s8 *)D_00428554) + 0x14)) + 0x54));
    dispatch_registered_resource_format(*((s32 *)(((s8 *)D_00428554) + 0x38)));
    temp_s1 = (unsigned char *)(*((s32 *)(((s8 *)D_00428554) + 0x40)) + 0x30);
    *((s32 *)(((s8 *)(var_v0 = temp_s1)) + 8)) =
        create_ordered_resource_record_with_children(*((s32 *)(((s8 *)D_00428554) + 0x38)), 0, 0);
    func_0020C160(*((s32 *)(((s8 *)var_v0) + 8)), D_00411EB0);
    ((Obj *)arg0)->cb = (func_00307660 == 0) ? (0) : ((s32)func_00307660);
    func_00305CD0();
}
