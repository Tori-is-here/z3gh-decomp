#include "m2c_prelude.h"

s64 func_002C84B0();
M2C_UNK dispatch_registered_resource_format();
extern void *D_0042838C;
extern void func_00271160();

void func_00271240(void *arg0)
{
    s32 new_var[2];
    M2C_UNK *var_v1;
    var_v1 = ((s8 *)arg0) + 0x30;
    if (*((s16 *)(((s8 *)(*((void **)(((s8 *)D_0042838C) + 8)))) + 4)) == 3) {
        if (func_002C84B0(*((s32 *)(((s8 *)D_0042838C) + 0x20)), D_0042838C) << 0x30 >> 0x30 != 1) {
            new_var[1] = (new_var[0] = 0);
            do {
                dispatch_registered_resource_format(
                    *((s32 *)(((s8 *)(*((void **)(((u8 *)D_0042838C) + new_var[1])))) + 0x54)));
                new_var[1] += 4;
                new_var[0] += 1;
            } while (new_var[0] < 3);
            *((s32 *)(((s8 *)D_0042838C) + 0x24)) = *((s32 *)(((s8 *)(*((void **)D_0042838C))) + 0x54));
            *((s32 *)(((s8 *)D_0042838C) + 0x28)) =
                *((s32 *)(((s8 *)(*((void **)(((s8 *)D_0042838C) + 4)))) + 0x54));
            *((s32 *)(((s8 *)D_0042838C) + 0x2C)) =
                *((s32 *)(((s8 *)(*((void **)(((s8 *)D_0042838C) + 8)))) + 0x54));
            *((void **)(((s8 *)arg0) + 0x1C)) = (&func_00271160 == 0) ? (0) : (&func_00271160);
            *var_v1 = 0;
        }
    }
}
