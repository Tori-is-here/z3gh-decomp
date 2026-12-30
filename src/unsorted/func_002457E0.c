#include "m2c_prelude.h"

M2C_UNK func_0020C220();
u8 * func_00217720(s16, s32);
s32 create_ordered_resource_record_with_children();
void *memset_00125858(void *, s32, u32);
extern s32 D_00427A54;
extern s32 D_00542778[];
extern void func_00214940();
extern void func_00214B00();

typedef struct {
    s8 pad_0[0x20];
    s32 unk_20;
    s8 pad_24[0x4];
    s32 unk_28;
} S_temp_s0;

void func_002457E0(u8 *arg0, s32 arg1)
{
    u8 *temp_s2;
    u8 *temp_v0;
    S_temp_s0 *temp_s0;
    temp_s2 = (u8 *)(D_00427A54 + (((s32)arg0) << 7));
    temp_v0 = func_00217720((s32)arg0, 4);
    if (temp_v0 != 0) {
        struct {
            s32 pad[2];
            void (*f1)();
            void (*f2)();
        } *obj = (void *)temp_v0;
        obj->f1 = func_00214940;
        obj->f2 = func_00214B00;
        temp_s0 = (S_temp_s0 *)(temp_v0 + 0x20);
        memset_00125858(temp_v0 + 0x20, 0, 0x50);
        *((s32 *)(temp_v0 + 0x10)) = create_ordered_resource_record_with_children(
            D_00542778[arg1], (arg0 != 0) ? (0x400020) : (0x400010), 0);
        if (((s32)(*((s32 *)(temp_v0 + 0x10)))) != 0) {
            func_0020C220((s32)(*((s32 *)(temp_v0 + 0x10))), *((s32 *)(temp_s2 + 0x20)), 0);
            temp_s0->unk_20 = D_00542778[0];
            temp_s0->unk_28 = 0x03002000;
        }
    }
}
