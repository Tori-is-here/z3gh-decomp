#include "m2c_prelude.h"

s32 func_00271500();
M2C_UNK func_00271570();
M2C_UNK func_00271650();
u8 * func_002C8520();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK request_audio_resource_on_route();
M2C_UNK set_audio_route_gain(s32 arg0, f32 arg1);
M2C_UNK set_audio_route_state();
extern u8 *D_004283AC;
extern f32 D_004960D4[];
extern void func_0027EAB0();
extern void func_0027EC40();

void func_0027EDB0(u8 *arg0)
{
    M2C_UNK *var_v0;
    M2C_UNK *var_v1;
    s32 new_var3[2];
    s32 *timer = arg0 + 0x30;
    u8 *temp_v1;
    u8 *new_var6;
    if (*((s16 *)(*((u8 **)(D_004283AC + 0xC)) + 4)) != 3) {
        return;
    }
    new_var3[1] = 0;
    new_var3[0] = 0;
    do {
        temp_v1 = D_004283AC + new_var3[0];
        *((s32 *)(temp_v1 + 0x10)) = *((s32 *)(*((u8 **)temp_v1) + 0x40));
        *((s32 *)(*(var_v0 = D_004283AC + new_var3[0]) + 0x40)) = 0;
        var_v0 = D_004283AC + new_var3[0];
        release_file_request(*var_v0, 0);
        var_v1 = D_004283AC + new_var3[0];
        *var_v1 = 0;
        dispatch_registered_resource_format(*((s32 *)(*((u8 **)(D_004283AC + new_var3[0] + 0x10)) + 0x50)));
        func_00271650(*((s32 *)(D_004283AC + new_var3[0] + 0x10)));
        new_var3[0] += 4;
        new_var3[1] += 1;
    } while (new_var3[1] < 4);
    *((s32 *)(D_004283AC + 0x28)) = *((s32 *)(*((u8 **)(D_004283AC + 0x10)) + 0x50));
    *((s32 *)(D_004283AC + 0x2C)) = *((s32 *)(*((u8 **)(D_004283AC + 0x14)) + 0x50));
    *((s32 *)(D_004283AC + 0x30)) = *((s32 *)(*((u8 **)(D_004283AC + 0x18)) + 0x50));
    *((s32 *)(D_004283AC + 0x34)) = *((s32 *)(*((u8 **)(D_004283AC + 0x1C)) + 0x50));
    *((u8 **)((new_var6 = D_004283AC) + 0x24)) = func_002C8520(*((s32 *)(D_004283AC + 0x34)), 0x3010, 0);
    *((s16 *)(*((u8 **)(D_004283AC + 0x24)) + 0x3A)) = 3;
    if (func_00271500(new_var6) != 0) {
        var_v0 = &func_0027EAB0;
        *timer = 0;
        *((M2C_UNK **)(arg0 + 0x1C)) = (var_v0 == 0) ? (0) : (var_v0);
        set_audio_route_gain(1, D_004960D4[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x210C3, 0);
    } else {
        func_00271570(1);
        var_v1 = &func_0027EC40;
        *((M2C_UNK **)(arg0 + 0x1C)) = (var_v1 == 0) ? (0) : (var_v1);
    }
}
