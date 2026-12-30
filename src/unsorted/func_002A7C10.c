#include "m2c_prelude.h"

M2C_UNK func_002A50E0();
M2C_UNK func_002A52F0();
M2C_UNK release_pool_block();
extern void *D_0042847C;

void func_002A7C10(void)
{
    s32 new_var3[2];
    void *temp_a0;
    void *temp_a0_2;
    s8 *new_var;
    if (D_0042847C != 0) {
        if (*((s32 *)(((s8 *)D_0042847C) + 0x48)) != 0) {
            new_var = D_0042847C;
            new_var3[0] = 0;
            if (0 < *((s32 *)new_var)) {
                new_var3[1] = 0;
                do {
                    temp_a0 = *((void **)(((u8 *)(*((void **)(new_var + 0x48)))) + new_var3[1]));
                    if (temp_a0 != 0) {
                        release_pool_block(temp_a0);
                        *((void **)(((u8 *)(*((void **)(new_var + 0x48)))) + new_var3[1])) = 0;
                    }
                    new_var3[1] += 4;
                    new_var3[0] += 1;
                } while (new_var3[0] < *((s32 *)new_var));
            }
            release_pool_block(*((void **)(new_var + 0x48)));
            *((void **)(new_var + 0x48)) = 0;
            temp_a0_2 = *((void **)(new_var + 0x54));
            if (temp_a0_2 != 0) {
                release_pool_block(temp_a0_2);
                *((void **)(new_var + 0x54)) = 0;
            }
        }
        func_002A52F0();
        func_002A50E0();
        if (D_0042847C != 0) {
            release_pool_block(D_0042847C);
            D_0042847C = 0;
        }
    }
}
