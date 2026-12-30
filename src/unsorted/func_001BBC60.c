#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Obj_001BA570_a0 Obj_001BA570_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001BA570:arg0 */
struct Obj_001BA570_a0 {
    u8 pad_0[0xb70];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x130];
    s32 unk_CA4; /* 0xca4 */
    s32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    u8 pad_CB6[0x2];
    s32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0xb64];
    s16 unk_1820; /* 0x1820 */
    u8 pad_1822[0x86];
    s32 unk_18A8; /* 0x18a8 */
    u8 pad_18AC[0x74D];
    s8 unk_1FF9; /* 0x1ff9 */
    s8 unk_1FFA; /* 0x1ffa */
    u8 pad_1FFB[0x2];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    u8 pad_2004[0xc];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};

/* Warning: missing "jr $ra" in last block of func_001BBC60 (.L001BA768). */

M2C_UNK reset_character_animation_action_state();
void scale_vector4(void *, void *, float);

void func_001BBC60(Obj_001BA570_a0 *arg0)
{
    long long var_v0;
    unsigned int var_v0_2;
    u8 *temp_a0;
    arg0->unk_CAE = arg0->unk_CAC;
    arg0->unk_CAC = 0x12;
    if (arg0->unk_CAE == arg0->unk_CAC) {
        arg0->unk_CB0 += 1;
    } else {
        arg0->unk_CB0 = 0;
    }
    if (!(-1 != -1)) {
        var_v0 = arg0->unk_CAC;
    }
    switch (var_v0) {
    case 0:
        arg0->unk_CB2 = 1;
        break;

    case 1:
        arg0->unk_CB2 = 2;
        break;

    case 4:
        arg0->unk_CB2 = 4;
        break;

    case 5:
        arg0->unk_CB2 = 8;
        break;

    case 6:
        arg0->unk_CB2 = 0x10;
        break;

    case 7:

    case 8:
        arg0->unk_CB2 = 0x20;
        break;

    case 9:
        arg0->unk_CB2 = 0x40;
        break;

    case 11:
        arg0->unk_CB2 = 0x80;
        break;

    default:
        arg0->unk_CB2 = 0;
        break;
    }

    if (arg0->unk_2010 != 0) {
        arg0->unk_CB2 |= 0x8000;
    }
    if (arg0->unk_2011 != 0) {
        arg0->unk_CB2 |= 0x4000;
    }
    if (arg0->unk_CB4 != 0) {
        var_v0_2 = 0x24;
    } else {
        var_v0_2 = 0x2A;
    }
    arg0->unk_B70 = var_v0_2;
    if (arg0->unk_1FF9 != 0) {
        arg0->unk_B70 += 0x100;
    }
    reset_character_animation_action_state(arg0);
    if (arg0->unk_1FF9 != 0) {
        arg0->unk_CA4 = 0x3A83126F;
        arg0->unk_CA8 = 0x3AC49BA6;
        if (arg0->unk_CAE == 0x10) {
            temp_a0 = &arg0->pad_0[0xD0];
            scale_vector4(temp_a0, temp_a0, 0.35f);
        } else {
            vu_clear(&arg0->pad_0[0xD0]);
        }
        arg0->unk_1FFA = 1;
    } else {
        arg0->unk_CA4 = 0x3F800000;
        arg0->unk_CA8 = 0;
        arg0->unk_1FFA = 0;
    }
    arg0->unk_CB8 = 0;
    arg0->unk_2003 = 0;
    arg0->unk_1FFD = 0;
    arg0->unk_1820 = 0;
    arg0->unk_18A8 = 0x42F00000;
    if (arg0->unk_1FF9 != 0 && ((s8 *)arg0)[0x2013] == 1)
        ((s8 *)arg0)[0x2004] = 0;
}
