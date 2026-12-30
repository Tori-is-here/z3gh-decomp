#include "m2c_prelude.h"

M2C_UNK memset_00125858();
M2C_UNK register_tcb();
M2C_UNK retire_tcb_records_by_masks();
extern void func_002D42D0();
extern void func_002D42E0();
extern u8 D_00426758[];
extern u8 D_00426768[];
extern void (*const D_0040F6E0[])();
extern u8 *D_00428160;
extern u8 *D_004284E8;

typedef struct {
    s8 pad_0[0x18];
    s32 unk_18;
    f32 unk_1C;
} S_p;

void func_002D48D0(void)
{
    S_p *p;
    s32 *part;
    if (D_004284E8) {
        retire_tcb_records_by_masks(0x20, 0x400000, 0);
    }
    if (D_004284E8 != 0) {
        memset_00125858(D_004284E8 + 0x20, 0, 0x10);
        register_tcb(func_002D42E0, 0, 0x4200, 0x20, 0x400002, D_00426758);
        register_tcb(func_002D42D0, 0, 0x3B00, 0x20, 0x400008, D_00426768);
        if (D_004284E8 == 0) {
            return;
        }
        p = (S_p *)D_004284E8;
        part = (s32 *)(((u8 *)p) + 8);
        *part = 0;
        p->unk_1C = -(*((f32 *)(D_00428160 + 0x8930)));
        p->unk_18 = 0;
        D_0040F6E0[*part]();
    }
}
