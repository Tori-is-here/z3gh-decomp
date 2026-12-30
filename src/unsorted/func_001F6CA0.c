#include "m2c_prelude.h"

extern s32 D_0042821C;
extern M2C_UNK D_004D2630[];
extern M2C_UNK D_004D26E0[];
extern s32 D_004D2230[];

void release_pool_block();
void set_record_word_0x38_to_minus_one();

void func_001F6CA0(s32 arg1)
{
    u8 *s0;
    u8 *s1;
    s32 i;
    s32 new_var;
    s0 = (u8 *)D_004D2630;
    if (s0 != ((u8 *)D_004D26E0)) {
        do {
            if ((*((s32 *)(s0 + 0x20)) & 0x4800) == 0x4800) {
                s1 = s0 + 0x30;
                if (((void *)(*((s32 *)(s0 + 0x44)))) != 0) {
                    release_pool_block(*((s32 *)(s0 + 0x44)));
                }
                if (((void *)(*((s32 *)(s1 + 0xC)))) != 0) {
                    release_pool_block(*((s32 *)(s1 + 0xC)));
                }
                if (((void *)(*((s32 *)(s1 + 0x10)))) != 0) {
                    set_record_word_0x38_to_minus_one(*((s32 *)(s1 + 0x10)));
                }
                for (i = 0; i < 0x100; i++) {
                    if (D_004D2230[i] == (new_var = (s32)s0)) {
                        *((s32 *)(*((s32 *)(s0 + 0x28)) + 0x24)) = *((s32 *)(s0 + 0x24));
                        *((s32 *)(*((s32 *)(s0 + 0x24)) + 0x28)) = *((s32 *)(s0 + 0x28));
                        D_004D2230[i] = 0;
                        D_0042821C -= 1;
                        break;
                    }
                }
            }
            s0 = *((u8 **)(s0 + 0x24));
        } while (s0 != ((u8 *)D_004D26E0));
    }
}
