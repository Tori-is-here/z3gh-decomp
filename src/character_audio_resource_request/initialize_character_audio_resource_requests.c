#include "m2c_prelude.h"

M2C_UNK set_audio_route_enabled();
extern u8 *D_00428160;
extern f32 D_004960CC[];
extern f32 D_004960D0[];

void initialize_character_audio_resource_requests(void)
{
    u8 *var_s3;
    M2C_UNK var_s2;
    s32 var_s1;
    u8 *temp_s0;
    temp_s0 = D_00428160;
    for (var_s1 = 0; var_s1 < 5; var_s1 += 1) {
        var_s3 = ((u8 *)(temp_s0 + 0x5C4)) + var_s1 * 0x20;
        *((s32 *)(var_s3 + 8)) = -1;
        *((s32 *)(var_s3 + 0xC)) = 0;
        *((s16 *)(var_s3 + 0x16)) = -1;
        *((s32 *)var_s3) = 0x3F800000;
        *((s32 *)(var_s3 + 0x18)) = 0xBF800000;
        switch (var_s1) {
        case 0:

        case 1:
            *((f32 *)(var_s3 + 4)) = *D_004960CC;
            var_s2 = 0;
            *((s32 *)(var_s3 + 8)) = var_s1;
            *((s16 *)(var_s3 + 0x14)) = 0x6A;
            break;

        case 2:

        case 3:

        case 4:
            *((f32 *)(var_s3 + 4)) = *D_004960D0;
            var_s2 = 1;
            *((s32 *)(var_s3 + 8)) = -1;
            *((s16 *)(var_s3 + 0x14)) = -1;
            *((s32 *)(var_s3 + 0x1C)) = 0;
            break;
        }

        set_audio_route_enabled(var_s1, var_s2);
    }

    *((s32 *)(temp_s0 + 0x66C)) = -1;
    *((s32 *)(temp_s0 + 0x670)) = 0;
    *((s16 *)(temp_s0 + 0x678)) = -1;
    *((s16 *)(temp_s0 + 0x67A)) = -1;
    *((s32 *)(temp_s0 + 0x664)) = 0x3F800000;
    *((s32 *)(temp_s0 + 0x67C)) = 0xBF800000;
    *((f32 *)(temp_s0 + 0x668)) = *D_004960D0;
    *((s32 *)(temp_s0 + 0x66C)) = -1;
    *((s32 *)(temp_s0 + 0x680)) = 0;
    *((s32 *)(temp_s0 + 0x684)) = -1;
}
