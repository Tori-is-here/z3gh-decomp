#include "m2c_prelude.h"

M2C_UNK release_file_request();
extern void *D_00428160;

typedef struct {
    s8 pad_0[0x40];
    void *unk_40;
} S_temp_a0;
typedef struct {
    s8 pad_0[0x8AE4];
    void *unk_8AE4;
} S_new_var;

void func_001B1540(void)
{
    S_temp_a0 *temp_a0;
    temp_a0 = ((S_new_var *)D_00428160)->unk_8AE4;
    if (((s32)temp_a0) != 0) {
        s8 *new_var2;
        new_var2 = D_00428160;
        *((void **)(new_var2 + 0x8AE4)) = temp_a0->unk_40;
        *((s32 *)(new_var2 + 0x8AE0)) = *((s32 *)(((s8 *)(*((void **)(new_var2 + 0x8AE4)))) + 0x50));
        temp_a0->unk_40 = 0;
        release_file_request(temp_a0, 0);
    }
}
