#include "m2c_prelude.h"

M2C_UNK func_0020B650();
extern s32 D_0042821C;
extern f32 D_004D27E4[];
extern s32 D_004D2230[];

void func_001F5280(u8 *arg0)
{
    s32 i;
    u8 *s1;
    s1 = arg0 + 0x30;
    if (!(D_004D27E4[0] <= 0.0f)) {
        func_0020B650(*((u8 **)(s1 + 8)));
        if (*((s32 *)(*((u8 **)(s1 + 8)) + 0x38)) < 0) {
            i = 0;
            do {
                if (((u8 **)D_004D2230)[i] == arg0) {
                    *((u8 **)(*((u8 **)(arg0 + 0x28)) + 0x24)) = *((u8 **)(arg0 + 0x24));
                    *((u8 **)(*((u8 **)(arg0 + 0x24)) + 0x28)) = *((u8 **)(arg0 + 0x28));
                    *((s32 *)(((u8 *)D_004D2230) + (i << 2))) = 0;
                    D_0042821C--;
                    break;
                }
                i++;
            } while (i < 0x100);
        }
    }
}
