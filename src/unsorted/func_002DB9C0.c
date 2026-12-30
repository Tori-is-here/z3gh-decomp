#include "m2c_prelude.h"

typedef struct Slot { s32 values[8]; } Slot;
typedef struct Work { u8 unknown_000[0x44A]; s16 unknown_44A, unknown_44C, unknown_44E; s32 unknown_450[2]; Slot slots[2]; s32 unknown_498[2]; s16 unknown_4A0, unknown_4A2, unknown_4A4, unknown_4A6, unknown_4A8; s32 unknown_4AC, unknown_4B0; f32 unknown_4B4, unknown_4B8; } Work;
extern Work *g_mode_reset_word_00428500;
extern void func_002EA1C0(void);
extern void func_002EAD70(void);
void func_002DB9C0(void)
{
    Work *work = g_mode_reset_word_00428500;
    s16 a = work->unknown_44A;
    s16 b = work->unknown_44C;
    s16 c = work->unknown_44E;
    s32 first[2];
    s32 second[2];
    Slot slots[2];
    s16 d = work->unknown_4A0;
    s16 e = work->unknown_4A2;
    s16 f = work->unknown_4A4;
    s16 g = work->unknown_4A6;
    s16 h = work->unknown_4A8;
    s32 k = work->unknown_4AC;
    s32 l = work->unknown_4B0;
    f32 x = work->unknown_4B4;
    f32 y = work->unknown_4B8;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        first[i] = work->unknown_450[i];
        for (j = 0; j < 8; j++)
            slots[i].values[j] = work->slots[i].values[j];
        second[i] = work->unknown_498[i];
    }
    func_002EA1C0();
    func_002EAD70();
    work = g_mode_reset_word_00428500;
    work->unknown_44A = a;
    work->unknown_44C = b;
    work->unknown_44E = c;
    work->unknown_4A0 = d;
    work->unknown_4A2 = e;
    work->unknown_4A4 = f;
    work->unknown_4A6 = g;
    work->unknown_4A8 = h;
    work->unknown_4AC = k;
    work->unknown_4B0 = l;
    work->unknown_4B4 = x;
    work->unknown_4B8 = y;
    for (i = 0; i < 2; i++) {
        work->unknown_450[i] = first[i];
        for (j = 0; j < 8; j++)
            work->slots[i].values[j] = slots[i].values[j];
        work->unknown_498[i] = second[i];
    }
}
