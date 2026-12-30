#include "m2c_prelude.h"

M2C_UNK configure_character_audio_resource_request();
extern void *g_render_data_base;

s32 func_001CD280(void *arg0, void *arg1)
{
    s32 var_s1;
    u8 *var_v1;
    f32 var_f1;
    s32 var_a0;
    s8 *new_var6;
    long new_var3;
    s32 var_a1;
    f32 new_var5;
    f32 new_var2;
    void *temp_v1;
    temp_v1 = *((void **)(((s8 *)arg1) + 0x2C));
    var_a1 = *((s32 *)(((s8 *)temp_v1) + 4));
    new_var3 = *((s32 *)temp_v1);
    new_var6 = g_render_data_base;
    switch (var_a1) {
    case -1:
        var_a1 = 0x6B;
        break;

    case -2:
        var_a1 = 0x6C;
        break;
    }

    new_var2 = *((f32 *)(new_var6 + 0x61C));
    var_s1 = 2;
    var_f1 = new_var2;
    var_a0 = 3;
    var_v1 = g_render_data_base;
    var_v1 = ((u8 *)var_v1) + 0x60;
    do {
        new_var5 = *((f32 *)(var_v1 + 0x5DC));
        if (!(var_f1 <= new_var5)) {
            var_f1 = new_var5;
            var_s1 = var_a0;
        }
        var_a0 += 1;
        var_v1 += 0x20;
    } while (var_a0 < 5);
    configure_character_audio_resource_request(((u8 *)g_render_data_base) + (var_s1 << 5) + 0x5C4, var_a1, new_var3,
                                               -1);
    *((s32 *)arg1) = var_s1;
    return 1;
}
