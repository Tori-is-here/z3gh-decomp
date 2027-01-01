#include "common.h"

typedef struct Decoder {
    u8 pad_00[0x10];
    s32 blocks;
    u8 pad_14[0xC];
    s16 *unknown_20;
    s16 *unknown_24;
} Decoder;

typedef struct Player {
    s32 unknown_00;
    s32 state;
    Decoder *decoder;
    u8 pad_0C[0x5C];
    s32 unknown_68;
    s32 unknown_6C;
    s32 unknown_70;
    u8 pad_74[4];
    s32 (*unknown_78)(void *, s32 *, s32 *, s32 *);
    void *unknown_7C;
    void (*unknown_80)(s32, s32, s32);
    s32 unknown_84;
    u8 pad_88[8];
    s32 unknown_90;
    s32 unknown_94;
    u8 pad_98[0x50];
    s32 unknown_E8;
} Player;

extern void (*D_003B7894)(Player *, s32, s16 *, s16 *);

s32 func_00162F08(Decoder *);
void func_00152780(Player *);
void func_00163018(Decoder *);
void func_00152948(Player *);
void func_00162FE8(Decoder *);

void func_00152AD0(Player *arg0)
{
    if (arg0->state == 1 && func_00162F08(arg0->decoder) == 0) {
        arg0->unknown_78(arg0->unknown_7C, &arg0->unknown_68, &arg0->unknown_6C, &arg0->unknown_70);
        func_00152780(arg0);
        arg0->state = 2;
    }
    if (arg0->state == 2) {
        func_00163018(arg0->decoder);
        if (func_00162F08(arg0->decoder) == 3) {
            if (arg0->unknown_E8 != 0) {
                Decoder *decoder = arg0->decoder;
                s32 i;
                for (i = 0; i < decoder->blocks * 32; i++)
                    D_003B7894(arg0, decoder->unknown_20[i], &decoder->unknown_20[i],
                               &decoder->unknown_24[i]);
            }
            func_00152948(arg0);
            func_00162FE8(arg0->decoder);
            arg0->unknown_80(arg0->unknown_84, arg0->unknown_94, arg0->unknown_90);
            arg0->state = 3;
        }
    }
}
