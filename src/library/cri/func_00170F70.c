#include "common.h"

extern const char D_0041C3E8[];
extern const char D_0041C418[];
extern s32 D_003D8F84;
extern u8 D_003D9220[0x8D0];
extern s32 D_003D921C;
extern s32 D_003D8F88;
extern u8 *D_003D8F8C;
extern s32 D_003D8F90;
extern void *D_003D9218;

void *memset(void *, s32, u32);
void func_001672D0(void);
u8 *func_00112598(s32);
void format_deci2_debug_output(const char *, ...);
void *func_00166F50(s32, s32, s32, s32);
void func_00167150(void *, void (*)(void), s32);
void func_00167160(void *, void (*)(void), s32);
void func_00167438(s32, s32, s32, s32, s32);
void func_00170C08(void);
void func_00170CA8(void);

void func_00170F70(void)
{
    if (D_003D8F84 == 0) {
        memset(D_003D9220, 0, 0x8D0);
        func_001672D0();
        D_003D921C = 0x880;
        D_003D8F88 = (s32)(D_003D9220 + 64) & ~63;
        if (D_003D8F8C == NULL) {
            D_003D8F8C = func_00112598(0x8D0);
            if (D_003D8F8C == NULL) {
                format_deci2_debug_output(D_0041C3E8);
                for (;;) {
                }
            }
        }
        D_003D8F90 = (s32)(D_003D8F8C + 64) & ~63;
        D_003D9218 = func_00166F50(0, D_003D8F88, D_003D8F90, D_003D921C);
        if (D_003D9218 == NULL) {
            format_deci2_debug_output(D_0041C418);
            for (;;) {
            }
        }
        func_00167150(D_003D9218, func_00170C08, 0);
        func_00167160(D_003D9218, func_00170CA8, 0);
        func_00167438(3, 0, 0, 0, 0);
    }
    D_003D8F84++;
}
