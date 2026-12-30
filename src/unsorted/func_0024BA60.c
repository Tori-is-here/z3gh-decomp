#include "m2c_prelude.h"

M2C_UNK func_00210170();
M2C_UNK func_00249080();
M2C_UNK func_0024D2C0();
M2C_UNK func_00257600();
M2C_UNK func_00260880();
M2C_UNK func_002D2810();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK set_record_word_0x38_to_minus_one();
extern void *D_00427A5C;
extern s32 g_render_data_base;
extern u8 D_00542810[];

void func_0024BA60(void)
{
    u8 *q;
    s32 i;
    s32 off;
    u8 *p;
    u8 *a;
    u8 *r;
    off = 0;
    p = D_00542810;
    for (i = 0; i < 2; i++) {
        r = ((u8 *)(g_render_data_base + off)) + 0x830;
        q = p + 0x10;
        if (*((s16 *)(p + 0x3E)) == 0) {
            func_00249080(*((s32 *)(r + 0x1350)), 1);
        }
        a = (u8 *)(*((s32 *)(q + 0x30)));
        if (a != 0) {
            set_record_word_0x38_to_minus_one(a);
            *((s32 *)(q + 0x30)) = 0;
        }
        off += 0x2030;
        p += 0x480;
    }

    retire_tcb_records_by_masks(0x400, 0x800002, 0);
    if (*((s16 *)(((s8 *)D_00427A5C) + 0x916)) != 0) {
        func_00210170();
        *((s16 *)(((s8 *)D_00427A5C) + 0x916)) = 0;
    }
    *((s16 *)(((s8 *)D_00427A5C) + 0x914)) = 0;
    func_0024D2C0();
    func_00257600();
    func_00260880();
    func_002D2810();
}
