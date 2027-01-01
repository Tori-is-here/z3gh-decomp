#include "common.h"

void func_0017CD68(s32, s32, u32);
void func_0017ED70(s32);

extern s32 D_003DCC38;

s32 func_0017EC60(s32 arg0, s32 arg1)
{
    s32 *var_v0;
    s32 var_a0;

    D_003DCC38 = arg1;
    func_0017CD68(arg1, 0, (arg0 * 0x35) + 4);
    func_0017ED70(D_003DCC38);
    var_v0 = D_003DCC38 + 0x10;
    (*(s32 *)((u8 *)D_003DCC38 + 0xC)) = arg0;
    if (arg0 > 0) {
        var_a0 = arg0;
        do {
            var_a0 -= 1;
            *var_v0 = 1;
            var_v0 = (s32 *)((u8 *)var_v0 + 0xD4);
        } while (var_a0 != 0);
    }
    return 0;
}
