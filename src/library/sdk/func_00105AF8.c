/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0039FE78: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0039fe78.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct Blk {
    int f00, f04, f08, f0C, f10, f14, f18, f1C;
} Blk;
typedef struct Ctx {
    char pad_000[0x12C];
    int f12C;
    char pad_130[0x13C - 0x130];
    int f13C;
    char pad_140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    char pad_1C8[0x878 - 0x1C8];
    int f878;
} Ctx;
extern char D_00414560[];
extern char D_00414588[];
extern void func_00106AA0(Ctx *s, int n);
extern void func_00106C08(Ctx *s);
extern void func_00106C00(Ctx *s);
extern void func_00109790(Ctx *s, char *msg, int a);
extern void func_00109738(Ctx *s, char *msg);
int func_001042C8();
int func_00104728();
int func_00104810();
int func_00105AF8(Ctx *s, int unused, int *p3, int *p4, Blk *b)
{
    int code;
    int mb;

    s->f12C = 0;
    func_00106C08(s);
    while (func_00104810(s, 24) != 1) {
        if (s->f878 != 0)
            break;
        func_00106AA0(s, 8);
    }
    code = func_00104810(s, 32);
    if (code < 0x101 || code > 0x1AF) {
        func_00109790(s, D_00414560, code);
        return 2;
    }
    func_00106C00(s);
    s->f1C4 = func_00104728(s, 5);
    if (func_00104728(s, 1) != 0) {
        func_00104728(s, 1);
        func_00106AA0(s, 7);
        while (func_00104728(s, 1) != 0)
            func_00106AA0(s, 8);
    }
    mb = func_001042C8(s);
    *p4 = mb;
    if (s->f12C != 0) {
        func_00109738(s, D_00414588);
        return 1;
    }
    *p3 = ((code & 0xFF) - 1) * s->f13C + mb - 1;
    *p4 = 1;
    s->f1C0 = 1;
    b->f14 = 0;
    b->f10 = 0;
    b->f04 = 0;
    b->f00 = 0;
    b->f1C = 0;
    b->f18 = 0;
    b->f0C = 0;
    b->f08 = 0;
    return 0;
}
