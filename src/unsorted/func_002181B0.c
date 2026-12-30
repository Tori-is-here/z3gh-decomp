#include "m2c_prelude.h"

void func_0020FD40(s32);
void func_00211BC0(s32);
void func_0021A730(void);
void func_00248480(void);
void func_0024BB60(void);
void *memset_00125858(void *, s32, u32);
extern void *D_004279D0;
extern void *D_0051E650[32];
extern s32 D_0051E654[32];
extern void *D_0051E6D0[32];
extern void *D_0051E6D4[32];

void func_002181B0(void)
{
    memset_00125858(D_004279D0, 0, 0xA0);
    memset_00125858(D_0051E650, 0, 0x80);
    memset_00125858(D_0051E6D0, 0, 0x80);
    D_0051E650[0] = D_0051E6D0;
    D_0051E654[0] = 0;
    D_0051E6D0[0] = 0;
    D_0051E6D4[0] = D_0051E650;
    func_00211BC0(-1);
    func_0020FD40(-1);
    func_0021A730();
    func_00248480();
    func_0024BB60();
}
