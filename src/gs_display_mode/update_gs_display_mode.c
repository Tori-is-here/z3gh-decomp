#include "m2c_prelude.h"


extern u32 D_0042805C;
extern s8 D_00428078;
extern s8 D_00428084;
extern f32 D_0042808C;
extern f32 D_00428090;
extern s32 D_00428094;
extern s32 D_00428098;
extern f32 D_004280AC;
extern f32 D_004280B0;
extern f32 D_004280B4;
extern f32 D_004280B8;
extern f32 D_004280BC;
extern f32 D_004280C0;
extern f32 D_004280C4;
extern f32 D_004280C8;
extern s32 D_00428118;
extern s32 D_0042811C;
extern f32 D_00428120;
extern f32 D_00428124;
extern s8 D_00428128;
extern f32 D_004346E8[];
extern f32 D_004346EC[];
extern f32 D_00434700[];
extern f32 D_00434704[];

/* The viewport transform's VU rows. Retail reserves a whole 4x4 matrix (64 bytes, 16-aligned:
   the frame is 0x40) and fills only its first two rows, which go to vf20/vf21. */
typedef union {
    u128 alignment;
    f32 m[4][4];
} DisplayVuMatrix;

u32 update_gs_display_mode(u32 arg0) {
    DisplayVuMatrix vectors;
    f32 var_f0_3;
    f32 var_f3;
    u32 temp_a1;
    u32 temp_v0;

    temp_v0 = D_0042805C;
    D_0042805C = arg0;
    if (D_00428128 != 0) {
        if ((temp_v0 ^ arg0) & 6) {
            u32 base_x = 16U;
            u32 temp_a2 = D_00428078 != 0 ? 8U : 16U;
            if (D_00428084 != 0) {
                D_00428120 = ((f32)base_x * D_0042808C) / D_004280AC;
                D_00428124 = ((f32)temp_a2 * D_00428090) / D_004280B0;
            } else {
                D_00428120 = (f32)base_x;
                D_00428124 = (f32)temp_a2;
            }
            if (arg0 & 6) {
                D_00428120 *= 0.75f;
                D_004280BC = (4.0f * D_004280AC) / 3.0f;
                D_004280C0 = D_004280B0;
                temp_a1 = arg0 & 6;
                switch (temp_a1) {                  /* irregular */
                case 2:
                    D_00428118 = (s32)(0x8000U - (u32)D_00428094 * 6U);
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00428098 * 8U;
                        D_0042811C = (s32)(center - scaled);
                    }
                    D_004280C4 = -0.5f * (D_004280BC - D_004280AC);
                    D_004280C8 = -0.5f * (D_004280C0 - D_004280B0);
                    break;
                case 4:
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00428094 * 8U;
                        D_00428118 = (s32)(center - scaled);
                    }
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00428098 * 8U;
                        D_0042811C = (s32)(center - scaled);
                    }
                    D_004280C4 = 0.0f;
                    D_004280C8 = -0.5f * (D_004280C0 - D_004280B0);
                    break;
                case 6:
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00428094 * 4U;
                        D_00428118 = (s32)(center - scaled);
                    }
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00428098 * 8U;
                        D_0042811C = (s32)(center - scaled);
                    }
                    D_004280C4 = -1.0f * (D_004280BC - D_004280AC);
                    D_004280C8 = -0.5f * (D_004280C0 - D_004280B0);
                    break;
                }
            } else {
                {
                    u32 center = 0x8000U;
                    u32 scaled = (u32)D_00428094 * 8U;
                    D_00428118 = (s32)(center - scaled);
                }
                {
                    u32 center = 0x8000U;
                    u32 scaled = (u32)D_00428098 * 8U;
                    D_0042811C = (s32)(center - scaled);
                }
                D_004280BC = D_004280AC;
                D_004280C0 = D_004280B0;
                D_004280C4 = 0.0f;
                D_004280C8 = 0.0f;
            }
            vectors.m[0][0] = D_00428120;
            vectors.m[0][1] = D_00428124;
            vectors.m[0][2] = D_00434700[0];
            vectors.m[0][3] = D_004346E8[0];
            vectors.m[1][0] = (f32)D_00428118;
            vectors.m[1][1] = (f32)D_0042811C;
            vectors.m[1][2] = D_00434704[0];
            vectors.m[1][3] = D_004346EC[0];
            {
                DisplayVuMatrix *input = &vectors;
                /* VU0 macro code */
                asm {
                    lqc2 vf20, 0(input)
                    lqc2 vf21, 0x10(input)
                }
            }
        }
        if ((temp_v0 ^ arg0) & 1) {
            if (arg0 & 1) {
                var_f3 = (3.0f * D_004280AC) / 4.0f;
                D_004280B4 = (3.0f * D_0042808C) / (4.0f * D_004280AC);
            } else {
                var_f3 = (3.0f * D_004280AC) / 4.0f;
                D_004280B4 = D_0042808C / D_004280AC;
            }
            if (D_00428078 == 0) {
                var_f0_3 = (f32) (u32) D_00428098;
                D_004280B8 = var_f0_3 / var_f3;
                return temp_v0;
            }
            {
                f32 multiplier = 2.0f;
                f32 height = (f32)(u32)D_00428098;
                D_004280B8 = (multiplier * height) / var_f3;
            }
        }
    }
    return temp_v0;
}
