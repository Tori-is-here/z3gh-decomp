#include "common.h"

void func_0015E250(void *);
void func_0015E0B8(void *);
s32 strlen_001284F0(const char *);
s32 func_0016B640(s32, ...);
s32 func_0015E008(s32, s32, s32, s32, s32);
void func_0015E318(void *, s32);
s32 func_0015E928(void *, s32, s32);
s32 func_0015E158(void *, s32);
s32 func_0015E1C8(void *);

extern s32 D_0041B4B8;

void func_0016B820(void *arg0)
{
    s32 temp_v0;
    s32 var_a3;
    s8 *temp_s2;
    s8 *temp_v0_2;
    u32 var_a1;
    void *temp_s1;

    temp_s1 = arg0 + ((*(s32 *)((u8 *)arg0 + 0x20)) << 5) + 0x38;
    if ((*(s32 *)((u8 *)arg0 + 0x24)) > 0) {
        func_0015E250((*(void **)((u8 *)arg0 + 0x28)));
        func_0015E0B8((*(void **)((u8 *)arg0 + 0x28)));
        temp_s2 = (*(s8 **)((u8 *)temp_s1 + 4));
        temp_v0 = strlen_001284F0(temp_s2);
        var_a1 = 0;
        var_a3 = 0;
        if (temp_v0 != 0) {
            do {
                temp_v0_2 = &temp_s2[var_a1];
                var_a1 += 1;
                var_a3 += (u8)*temp_v0_2;
            } while (var_a1 < (u32)temp_v0);
        }
        if (var_a3 != (*(s32 *)((u8 *)temp_s1 + 8))) {
            func_0016B640((s32)&D_0041B4B8, (*(s8 **)((u8 *)temp_s1 + 4)), temp_v0, var_a3);
            return;
        }
        func_0015E008((s32)(*(void **)((u8 *)arg0 + 0x28)), (s32)(*(s8 **)((u8 *)temp_s1 + 4)),
                      (*(s32 *)((u8 *)temp_s1 + 0xC)), (*(s32 *)((u8 *)temp_s1 + 0x10)),
                      (*(s32 *)((u8 *)temp_s1 + 0x14)));
        func_0015E318((*(void **)((u8 *)arg0 + 0x28)), (*(s32 *)((u8 *)temp_s1 + 0x14)));
        (*(s32 *)((u8 *)arg0 + 0x2C)) = (s32)(*(s32 *)((u8 *)temp_s1 + 0x14));
        (*(s32 *)((u8 *)temp_s1 + 0x1C)) = 0;
        (*(s8 *)((u8 *)arg0 + 2)) = 0;
        func_0015E928((*(void **)((u8 *)arg0 + 0x28)), (*(s32 *)((u8 *)arg0 + 0x14)),
                      (*(s32 *)((u8 *)arg0 + 0x18)));
        func_0015E158((*(void **)((u8 *)arg0 + 0x28)), 0);
        func_0015E1C8((*(void **)((u8 *)arg0 + 0x28)));
        (*(s8 *)((u8 *)arg0 + 2)) = 1;
        (*(s32 *)((u8 *)temp_s1 + 0x18)) = 1;
    }
}
