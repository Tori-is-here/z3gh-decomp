#include "m2c_prelude.h"

M2C_UNK func_001F3600();
s32 func_00230260();
extern u8 *g_mode_reset_word_0042846C;

void func_002A2990(void *arg0)
{
    s32 *tbl = (s32 *)g_mode_reset_word_0042846C;
    if (func_00230260(tbl[tbl[0xB0 / 4] + 0x78 / 4]) != 0xFF) {
        return;
    }
    func_001F3600(-1, 0);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
