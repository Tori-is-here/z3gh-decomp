#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_002D3900 (.L002CB638). */

M2C_UNK func_0022AA80();
M2C_UNK func_002F3F10();
M2C_UNK select_character_audio_variant_and_request();
extern void (*D_0040F6E0[])(void *);
extern s32 (*D_0040F720[])(void);
extern void *D_00428160;
extern void *D_004284E8;

typedef struct {
    s8 pad_0[0x8];
    s32 unk_8;
    s32 unk_C;
    s8 pad_10[0x8];
    s32 unk_18;
    f32 unk_1C;
} S_temp_s0;

void func_002D3900(void)
{
    s32 temp_v0;
    S_temp_s0 *temp_s0;
    temp_s0 = D_004284E8;
    if (*((s16 *)(((s8 *)D_00428160) + 0x8984)) != 0) {
        func_002F3F10(0);
    } else {
        func_002F3F10(1);
    }
    temp_v0 = D_0040F720[temp_s0->unk_C]();
    switch (temp_v0) {
    case 1:
        func_0022AA80(0x23, 0);
        select_character_audio_variant_and_request(0xB, 0);

    case 2:
        temp_s0 = D_004284E8;
        if (temp_s0 != 0) {
            temp_s0->unk_8 = 2;
            temp_s0->unk_1C = -(*((f32 *)(((s8 *)D_00428160) + 0x8930)));
            temp_s0->unk_18 = 0;
            ((void (**)())D_0040F6E0)[temp_s0->unk_8]();
        }
    }
}
