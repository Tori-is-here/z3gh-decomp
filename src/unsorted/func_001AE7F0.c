#include "m2c_prelude.h"

s32 func_002D4850();
M2C_UNK update_character_completion_state();
extern u8 *D_00428160;

typedef struct { u8 pad[0x13A4]; s16 v; u8 pad13A6[0x2030 - 0x13A6]; } Chr;

typedef struct {
    s8 pad_0[0x8918];
    s32 unk_8918;
    s8 pad_891C[0x20];
    s32 unk_893C;
    s32 unk_8940;
    s32 unk_8944;
} S_base;

s32 func_001AE7F0(void)
{
    S_base *base = (S_base *)D_00428160;
    Chr *chars = (Chr *)(((u8 *)base) + 0x830);
    s32 i = 0;
    if (0 < base->unk_8918) {
        Chr *p = chars;
        do {
            update_character_completion_state(p);
            i++;
            p++;
        } while (i < base->unk_8918);
    }
    if (func_002D4850() == 4) {
        base->unk_893C = 5;
        base->unk_8940 = 0;
        base->unk_8944 = (chars + base->unk_8940)->v;
        return 1;
    }
    return 0;
}
