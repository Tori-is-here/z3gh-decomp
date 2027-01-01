/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s64 d;
    s16 h;
    s16 pad[3];
} SfxQ;
extern volatile s32 D_003DF334;
extern s32 D_003DF338;
extern s32 D_003DF33C;
extern volatile u32 *D_0041F740[];
extern volatile s32 *D_0041F750[];
extern volatile SfxQ D_0044AA78;
extern volatile SfxQ D_0044AA88;
extern volatile SfxQ *volatile D_0044AA98;
extern volatile s32 D_0044AA9C;
void func_001A6588(s32);
void func_001A6158(s32 a0)
{
    volatile u32 *e;
    u32 v;

    D_003DF334++;
    if (D_003DF334 >= 2 && D_003DF338 == a0)
        return;
    D_003DF338 = a0;
    if (a0 == -1) {
        func_001A6588(1);
        return;
    }
    func_001A6588(0x8CA00);
    D_003DF33C = v = *(e = D_0041F740[a0]);
    if ((v & 0xC7) != 0x82) {
        *D_0041F750[a0] = 0;
        *e = 0x82;
    }
    D_0044AA78.h = *D_0041F750[a0];
    D_0044AA78.d = 0;
    D_0044AA88 = D_0044AA78;
    D_0044AA98 = &D_0044AA78;
    D_0044AA9C = 0;
}
