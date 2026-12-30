#include "m2c_prelude.h"
void func_00134600(s32, s32, s32);
void func_00145040(s32, s32, s32, s32);
void func_00145200(s32, s32, f32);
void func_00310CC0(void *, s32, s32, s32);
void func_00310F60(void);
void retire_tcb_record(s32);
extern u8 *g_mode_reset_word_0042855C;
extern u8 D_0058664E[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
void func_00311A20(s32 arg0)
{
    f32 vec[4];
    u32 flags;
    flags = *(u16 *)(D_0058664E + D_0046A5D6[0] * 0xB8);
    func_00134600(0, 10000, D_0046A5D6[0]);
    vec[0] = 320.0f;
    vec[1] = 360.0f;
    vec[2] = 10.0f;
    vec[3] = 1.0f;
    func_00310CC0(vec, *(s32 *)(g_mode_reset_word_0042855C + 0xE0), 0, 0x600000);
    func_00310F60();
    if (flags & 0x4000) {
        func_00145200(0, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f)) {
            func_00145040(0, 0, 3, 0);
        }
        retire_tcb_record(arg0);
    }
}
