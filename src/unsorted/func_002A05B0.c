#include "m2c_prelude.h"

M2C_UNK func_0029F740();
extern u8 *g_mode_reset_word_00428464;

void func_002A05B0(void)
{
    s8 temp_a1;
    u8 *temp_v1;
    temp_a1 = *(g_mode_reset_word_00428464 + 0x1BD);
    switch (temp_a1) {
    case 0:
        temp_v1 = *((u8 **)(g_mode_reset_word_00428464 + 0xC));
        if (temp_v1 != 0) {
            if (*((s16 *)(temp_v1 + 4)) != 3)
                return;
        }
        func_0029F740();
        *(g_mode_reset_word_00428464 + 0x1BD) = 2;
        break;

    case 1:
        return;

    case 2:
        return;

    case 3:
        return;
    }
}
