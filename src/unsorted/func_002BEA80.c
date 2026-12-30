#include "m2c_prelude.h"

u8 * allocate_pool_block();
u8 * register_tcb(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern M2C_UNK D_00426430[];
extern M2C_UNK D_00426440[];
extern void func_002BE920();
extern void func_002BE950();

typedef struct {
    s32 unk_0;
    s8 pad_4[0xAC];
    s16 unk_B0;
    s16 unk_B2;
    s16 unk_B4;
    s16 unk_B6;
    s16 unk_B8;
    s16 unk_BA;
    s32 unk_BC;
    s32 unk_C0;
} S_temp_v0;

extern void initialize_view_transform_parameters(void *);
u8 *func_002BEA80(s16 arg0, s16 arg1, s16 arg2)
{
    u8 *temp_s0;
    S_temp_v0 *temp_v0;
    u8 *data;
    temp_s0 = register_tcb(&func_002BE920, &func_002BE950, 0x2A00, 8, 2, &D_00426430);
    data = temp_s0 + 0x10;
    temp_v0 = (S_temp_v0 *)allocate_pool_block(0xE0, 0, D_00426440, 0x4E);
    *((u8 **)(data + 0x20)) = (u8 *)temp_v0;
    temp_v0->unk_0 = 0;
    temp_v0->unk_B0 = 0;
    temp_v0->unk_B2 = arg0;
    temp_v0->unk_B4 = arg1;
    temp_v0->unk_B6 = arg2;
    temp_v0->unk_B8 = -1;
    temp_v0->unk_BA = -1;
    temp_v0->unk_BC = 0;
    temp_v0->unk_C0 = 0;
    initialize_view_transform_parameters(((u8 *)temp_v0) + 0x10);
    return temp_s0;
}
