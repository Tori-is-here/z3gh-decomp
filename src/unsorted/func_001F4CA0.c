#include "m2c_prelude.h"

M2C_UNK func_0020B650();
extern s32 D_0042821C;
extern M2C_UNK D_004D2230[];
extern s32 D_004D2230[];

void func_001F4CA0(u8 *arg0)
{
    s32 *p30 = (s32 *)(arg0 + 0x30);
    s32 var_a1;
    s32 *var_a0;
    func_0020B650(*((s32 *)(arg0 + 0x58)));
    if (*((s32 *)(*(p30 + 10) + 0x38)) < 0) {
        var_a1 = 0;
        var_a0 = D_004D2230;
        do {
            if (((u8 *)(*var_a0)) == arg0) {
                *((u8 **)(*((u8 **)(arg0 + 0x28)) + 0x24)) = *((u8 **)(arg0 + 0x24));
                *((u8 **)(*((u8 **)(arg0 + 0x24)) + 0x28)) = *((u8 **)(((0, arg0)) + 0x28));
                D_004D2230[var_a1] = 0;
                D_0042821C -= 1;
                break;
            }
            var_a1 += 1;
            var_a0 += 1;
        } while (var_a1 < 0x100);
    }
}
