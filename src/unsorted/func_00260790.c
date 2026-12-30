#include "m2c_prelude.h"
#include "vu_inline.h"

u8 *func_0020D630(void *, s16, s16);
void func_002605A0(void *, void *);
s32 strncmp_001287D8(const void *, const void *, s32);
extern u8 D_004225B0[];
extern u8 *D_00427C10;

void func_00260790(u8 *arg0)
{
    u8 *data;
    u8 *entries;
    s32 i;
    s32 count = 0;
    u8 *entry;
    data = func_0020D630(*((void **)(*((u8 **)(arg0 + 0x10)) + 0x1350)), (int)(*((s16 *)(arg0 + 0x14))),
                        (int)(*((s16 *)(arg0 + 0x16))));
    if (strncmp_001287D8(data, D_004225B0, 4) == 0) {
        count = *((s32 *)(data + 8));
        entries = data + *((s32 *)(data + 0xC));
        vu_copy(D_00427C10, arg0);
    }
    i = 0;
    while (i < count) {
        entry = entries + i * 0xB0;
        if (!(*((f32 *)(entry + 0x68)) <= 0.0f)) {
            func_002605A0(*((void **)(arg0 + 0x10)), entry);
        }
        i++;
    }
}
