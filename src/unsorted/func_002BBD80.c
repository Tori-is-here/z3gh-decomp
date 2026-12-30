#include "m2c_prelude.h"

M2C_UNK func_00145040();
void func_00145200(s32, s32, f32);
u8 *register_tcb(void (*)(), s32, s32, s32, s32, void *);
s32 sprintf_00127DD8(char *, const char *, ...);
extern char D_00426250[];
extern u8 *g_mode_reset_word_004284C8;
extern f32 D_004960D0[];
extern void func_002BA1A0();
extern void func_002BBC30();

void func_002BBD80(u8 *arg0)
{
    char sp40[16];
    s32 temp_a3;
    s32 temp_v1;
    s32 *temp_s2;
    u8 *temp_s1;
    u8 **temp_s0;
    u8 *temp_a1;
    temp_a3 = *((s32 *)(arg0 + 0x30));
    temp_a1 = g_mode_reset_word_004284C8 + temp_a3 * 0x1CC;
    temp_s1 = temp_a1 + 0x44;
    temp_s2 = (s32 *)(arg0 + 0x30);
    if (*((s32 *)(temp_a1 + 0x50)) == 3) {
        *((M2C_UNK **)(arg0 + 0x1C)) = (func_002BBC30 == 0) ? (0) : ((M2C_UNK *)func_002BBC30);
        temp_a3 = *temp_s2;
        temp_s0 = (u8 **)(g_mode_reset_word_004284C8 + temp_a3 * 8 + 0x1C);
        sprintf_00127DD8(sp40, D_00426250, temp_a3);
        *temp_s0 = register_tcb(&func_002BA1A0, 0, *((s32 *)(g_mode_reset_word_004284C8 + 0x38)), 0x200, 0x400, sp40);
        *((s32 *)(*temp_s0 + 0x30)) = *temp_s2;
        temp_v1 = *((s32 *)(temp_s1 + 0x10));
        switch (temp_v1) {
        case 0:
            *((s32 *)(temp_s1 + 0xDC)) = 0x15;
            *((s32 *)(temp_s1 + 0xE4)) = 0;
            break;

        case 1:
            *((s32 *)(temp_s1 + 0xDC)) = 0x13;
            *((s32 *)(temp_s1 + 0xE4)) = 0;
            break;

        case 2:
            *((s32 *)(temp_s1 + 0xDC)) = 0x15;
            *((s32 *)(temp_s1 + 0xE4)) = 0;
            break;
        }

        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 0x15, 0);
        }
        *((s32 *)(temp_s1 + 0x118)) = 1;
    }
}
