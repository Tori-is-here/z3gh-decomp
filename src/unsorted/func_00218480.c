#include "m2c_prelude.h"

extern s32 D_00428160;

s32 func_00218480(s32 arg0)
{
    u8 *new_var2;
    u8 *base;
    s32 val;
    s32 sub;
    s32 result;
    base = (u8 *)(D_00428160 + arg0 * 0x2030);
    new_var2 = base + 0x830;
    val = *((s32 *)(base + 0x252C));
    if (val == 0x22 || val == 0x24 || val == 0x23) {
        result = 0x1E;
    } else {
        if (val == 0x28) {
            result = 0x1D;
        } else {
            if (val == 0x29) {
                result = 0x1F;
            } else {
                if (val == 0x25) {
                    result = 0x1C;
                } else {
                    sub = *((s32 *)(new_var2 + 0xB9C));
                    if (sub == 0x46 || sub == 0x47 || sub == 0x5B || sub == 0x5C) {
                        result = 0x20;
                    } else {
                        result = 0x1B;
                    }
                }
            }
        }
    }
    return result;
}
