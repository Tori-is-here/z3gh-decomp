#include "m2c_prelude.h"

u32 func_00271500();
M2C_UNK func_00271520();
M2C_UNK func_0027BF80();
s32 query_render_animation_mask(s32, f32);
M2C_UNK request_audio_resource_on_route();
void set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
extern M2C_UNK func_0027E1C0[];
extern s32 D_0040C170[];
extern f32 D_0042803C;
extern u8 *D_004283AC;
extern f32 D_004960D4[];

void func_0027EC40(u8 *arg0)
{
    s32 *new_var;
    s32 temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    M2C_UNK *var_v1;
    char new_var2;
    new_var = (s32 *)(arg0 + 0x30);
    temp_s0 = -1;
    temp_s0 &= query_render_animation_mask(*((s32 *)(*((u8 **)(*((u8 **)(D_004283AC + 0x28)) + 0x1C)) + 4)),
                                           *((s32 *)(D_004283AC + 0xA0)) * D_0042803C);
    *((s32 *)(D_004283AC + 0xA0)) += 1;
    *((s32 *)(D_004283AC + 0x100)) += 1;
    *((s32 *)(D_004283AC + 0x130)) += 1;
    *((s32 *)(D_004283AC + 0x190)) += 1;
    new_var2 = 0;
    *((s32 *)(D_004283AC + 0xD0)) += 1;
    func_0027BF80();
    if (temp_s0 == 0xFF) {
        temp_s0_2 = D_004283AC + 0xC8;
        *((s32 *)(temp_s0_2 + 0x10)) = func_00271500() & 0xFF;
        temp_s0_3 = D_004283AC + 0xC8;
        *((s32 *)(temp_s0_3 + 0x10)) = (func_00271500() & 0xFF) + new_var2;
        func_00271520(2, *((s32 *)(temp_s0_3 + 0x10)));
        temp_s0 = D_0040C170[func_00271500() & 0xFF];
        set_audio_route_gain(1, D_004960D4[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, temp_s0 | 0x20000, 0);
        *new_var = 0x3C;
        if (func_0027E1C0 == 0) {
            var_v1 = 0;
        } else {
            var_v1 = func_0027E1C0;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1;
    }
}
