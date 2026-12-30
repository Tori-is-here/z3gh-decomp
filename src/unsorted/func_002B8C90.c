#include "m2c_prelude.h"

extern M2C_UNK D_00496120[];
extern M2C_UNK D_00496128[];

s32 func_002B8C90(u8 *arg0)
{
    s32 count[2];
    unsigned char new_var4[1];
    s32 *temp_t3;
    s32 var_t2;
    s32 var_v0;
    s32 *var_t1;
    s8 *new_var;
    temp_t3 = arg0 + 0xBC;
    count[1] = *((s32 *)(arg0 + 0xBC));
    if (count[1] == 0) {
        return 0;
    }
    var_t2 = 0;
    var_v0 = 0;
    if (0 < count[1] != 0) {
        var_t1 = temp_t3;
    loop_5:
        var_t2 += *((u8 *)((new_var = D_00496120) + var_t1[1] * 0x28 + 8)) & 7;

        if (var_t2 != *((s32 *)(arg0 + 0x20))) {
            var_v0 += 1;
            var_t1 += 1;
            if (var_v0 < count[1]) {
                goto loop_5;
            }
        }
    }
    if (var_v0 > 0) {
        if (var_v0 == count[1]) {
            *((s32 *)(arg0 + 0x20)) = *((s32 *)(arg0 + 0x20)) - 1;
        } else {
            new_var = D_00496128;
            new_var4[0] = *(new_var + temp_t3[var_v0 + 1] * 0x28);
            *((s32 *)(arg0 + 0x20)) = *((s32 *)(arg0 + 0x20)) - (new_var4[0] & 7);
        }
    }
    return var_v0;
}
