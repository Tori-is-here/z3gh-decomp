#include "common.h"

void func_001708E0(s32);
void func_00171278(void *);
void *memset(void *, s32, u32);
s32 func_00112700(s32);

extern s32 D_003D08D0;
extern s32 D_003D08DC;
extern s8 D_003D08E4;
extern s32 D_003D0920;

void func_0016D418(void)
{
    s32 *temp_a0_2;
    s32 *var_s0;
    s32 temp_v0;
    s32 var_s1;
    void **temp_v0_2;
    void *temp_a0;

    var_s1 = 0;
    if (D_003D08D0 > 0) {
        var_s0 = &D_003D0920;
        do {
            temp_v0 = (*(s32 *)((u8 *)var_s0 + 4));
            if (temp_v0 != 0) {
                func_001708E0(temp_v0);
            }
            temp_v0_2 = (*(void ***)((u8 *)var_s0 + 8));
            if (temp_v0_2 != 0) {
                (*(void (**)(void **))((u8 *)*temp_v0_2 + 0xC))(temp_v0_2);
            }
            temp_a0 = (*(void **)((u8 *)var_s0 + 0xC));
            if (temp_a0 != 0) {
                func_00171278(temp_a0);
            }
            temp_a0_2 = var_s0;
            var_s0 = (s32 *)((u8 *)var_s0 + 0x18);
            memset(temp_a0_2, 0, 0x18);
            var_s1 += 1;
        } while (var_s1 < D_003D08D0);
    }
    if (D_003D08E4 == 1) {
        func_00112700(D_003D08DC);
        D_003D08DC = 0;
        D_003D08E4 = 0;
    }
}
