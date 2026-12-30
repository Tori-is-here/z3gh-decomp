#include "m2c_prelude.h"

M2C_UNK func_002ED840();
M2C_UNK func_002ED860();
M2C_UNK func_002F7460();
M2C_UNK func_002F81B0();
M2C_UNK func_002F8710();
M2C_UNK func_002F8CD0();
M2C_UNK func_002F8F40();
s16 func_002FF800();
s16 func_002FF810();
M2C_UNK func_002FF820();
extern s64 D_0046A5B0[];
extern void func_002F99C0();
extern void func_002F9CC0();

void func_002F9A40(u8 *arg0)
{
    void *var_v1;
    s16 temp_a2;
    u8 *s0;
    s32 flag;
    flag = 0;
    s0 = *((u8 **)(arg0 + 0x30));
    func_002F8710(s0);
    func_002F7460(s0, 1);
    if (func_002FF810(*((s32 *)(s0 + 0x5C))) == 4) {
        if (func_002FF800(*((s32 *)(s0 + 0x5C))) == 0) {
            flag = 1;
        }
        func_002FF820(*((s32 *)(s0 + 0x5C)));
        *((s32 *)(s0 + 0x5C)) = 0;
        if (flag != 0) {
            temp_a2 = *((s16 *)(s0 + 0x14));
            *(((s8 *)D_0046A5B0) + temp_a2 * 42 + 0x2B5E6) = 0;
            func_002F8CD0(s0, 0);
            func_002F8F40(s0);
            func_002F81B0(s0);
            *((s16 *)(s0 + 0x18)) = 4;
            func_002ED860(0x3000, 0);
            func_002ED840(6, -1, 0);
            if (&func_002F99C0 == 0) {
                var_v1 = 0;
            } else {
                var_v1 = &func_002F99C0;
            }
            *((void **)(arg0 + 0x1C)) = var_v1;
        } else {
            if (&func_002F9CC0 == 0) {
                var_v1 = 0;
            } else {
                var_v1 = &func_002F9CC0;
            }
            *((void **)(arg0 + 0x1C)) = var_v1;
        }
    }
}
