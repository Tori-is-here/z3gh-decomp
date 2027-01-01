#include "common.h"

extern s32 D_003DEA98;

void func_0019FEB8(void *arg0, s32 *arg1, f32 fparg0, f32 fparg1)
{
    f32 temp_f1;
    s32 var_t0;
    s32 var_v0;
    void *temp_a2;

    temp_f1 = (f32)(*(s32 *)((u8 *)arg0 + 0xA58));
    temp_a2 = arg0 + 0xCC0;
    if ((fparg1 + temp_f1) < fparg0) {
        *arg1 = 0;
        return;
    }
    if (fparg0 <= (fparg1 - temp_f1)) {
        *arg1 = 1;
        if (((*(f32 *)((u8 *)temp_a2 + 0x2BC)) != fparg0) && ((*(f32 *)((u8 *)temp_a2 + 0x2B4)) != fparg0)) {
            (*(f32 *)((u8 *)temp_a2 + 0x2B4)) = fparg0;
            (*(s32 *)((u8 *)temp_a2 + 0x2B0)) = (s32)((*(s32 *)((u8 *)temp_a2 + 0x2B0)) + 1);
        }
    } else {
        var_t0 = 0;
        if ((D_003DEA98 == 0xEA24) && ((*(s32 *)((u8 *)arg0 + 0x920)) < 3)) {
            var_t0 = (*(s32 *)((u8 *)temp_a2 + 0x2A0)) == 0x3E8;
        }
        if (var_t0 >= (*(s32 *)((u8 *)temp_a2 + 0x2B0))) {
            var_v0 = (*(s32 *)((u8 *)temp_a2 + 0x2B8));
            goto block_16;
        }
        var_v0 = 1;
        if (fparg1 < fparg0) {
            *arg1 = 0;
        } else {
        block_16:
            *arg1 = var_v0;
        }
        (*(s32 *)((u8 *)temp_a2 + 0x2B0)) = 0;
        (*(f32 *)((u8 *)temp_a2 + 0x2BC)) = fparg0;
        (*(s32 *)((u8 *)temp_a2 + 0x2B8)) = (s32)*arg1;
    }
}
