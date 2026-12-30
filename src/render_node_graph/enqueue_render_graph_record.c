#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
extern s32 D_004282A0;
extern s32 D_004282A8;
extern s32 D_004282AC;
extern s32 D_004282B0;
extern u8 *D_004282B4;

void enqueue_render_graph_record(s32 arg0, s32 arg1)
{
    u8 *var_a2;
    s32 temp_a2;
    s32 var_a3;
    *((s32 *)(D_004282A0 + D_004282A8 * 4)) = arg0;
    temp_a2 = D_004282A8 + 1;
    D_004282A8 = temp_a2;
    if (temp_a2 == D_004282AC) {
        D_004282A8 = 0;
    }
    if (arg1 != 0 && ((var_a3 = 0, 0 < D_004282B0 != 0))) {
        var_a2 = D_004282B4;
        do {
            if (*((s32 *)var_a2) == arg0) {
                memcpy_001256A0(D_004282B4 + var_a3 * 8, D_004282B4 + (var_a3 + 1) * 8,
                                (D_004282B0 - var_a3) * 8, var_a3);
                D_004282B0 -= 1;
                break;
            }
            var_a3 += 1;
            var_a2 += 8;
        } while (var_a3 < D_004282B0);
    }
}
