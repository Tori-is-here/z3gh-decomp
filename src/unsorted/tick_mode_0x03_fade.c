#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_00145040();
void func_00145200(s32 a, s32 b, f32 c);
M2C_UNK begin_fade_increment_with_callbacks();
extern s32 D_004281F0;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern s32 D_0046A5DC[];
extern f32 D_004960D0[];
extern void func_001F3610();
extern void finish_mode_0x03_fade();

void tick_mode_0x03_fade(u8 *arg0)
{
    s32 temp_v1;
    void *callback;
    if (!leave_mode_if_requested()) {
        if ((*D_0058664E | *D_00586706) & 8) {
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f)) {
                func_00145040(0, 0, 0, 0);
            }
            callback = (&finish_mode_0x03_fade == 0) ? (0) : (&finish_mode_0x03_fade);
            *((void **)(arg0 + 0x1C)) = callback;
            begin_fade_increment_with_callbacks(-1, &func_001F3610, 0);
            return;
        }
        temp_v1 = *D_0046A5DC - 1;
        *D_0046A5DC = temp_v1;
        if (temp_v1 == 0) {
            callback = (&finish_mode_0x03_fade == 0) ? (0) : (&finish_mode_0x03_fade);
            *((void **)(arg0 + 0x1C)) = callback;
            begin_fade_increment_with_callbacks(-1, &func_001F3610, 0);
            return;
        }
        if (D_004281F0 != -1) {
            callback = (&finish_mode_0x03_fade == 0) ? (0) : (&finish_mode_0x03_fade);
            *((void **)(arg0 + 0x1C)) = callback;
            begin_fade_increment_with_callbacks(-1, &func_001F3610, 0);
        }
    }
}
