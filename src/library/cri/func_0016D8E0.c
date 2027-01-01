#include "common.h"

void format_deci2_debug_output(const char *, ...);
void *func_00112598(s32);
s32 func_00166F50(s32, u8 *, u8 *, s32);
void func_00167150(s32, void (*)(void), s32);
void func_00167160(s32, void (*)(void), s32);
void func_001672D0(void);
void func_00167438(s32, s32 *, s32, s32, s32);
void func_0016DC08(void);
void func_00170B78(void);
void func_00170F70(void);
void *memset(void *, s32, u32);
void ps2rna_init_psj(void);

extern volatile s32 D_003CF928;
extern s32 D_003D08D0;
extern s32 D_003D08D8;
extern s32 D_003D08E8;
extern u8 *D_003D08EC;
extern u8 *D_003D08F0;
extern s32 D_003D08F4;
extern s32 D_003D090C;
extern u8 *D_003D0910;
extern u8 *D_003D0914;
extern u8 *D_003D0918;
extern s32 D_003D3360;
extern s32 D_003D3364;
extern u8 D_003D3368[];
extern const char D_0041BEE8[];
extern const char D_0041C020[];
extern const char D_0041C068[];
extern const char D_0041C090[];

void func_0016D578(void);
void func_0016D5D8(void);

#define ALIGN(address, extra) ((u8 *)(((u32)(address) + (extra)) & ~0x3F))

void func_0016D8E0(void)
{
    s32 buffer[4];
    s32 mode = D_003D08D8;
    s32 value = D_003CF928;

    if (mode == 1 && D_003D08D0 <= 0)
        return;
    if (D_003D090C == 0) {
        func_00170B78();
        func_00170F70();
        func_001672D0();
        func_0016DC08();
        ps2rna_init_psj();
        memset(D_003D3368, 0, 0x8D0);
        D_003D3364 = 0x880;
        D_003D0910 = ALIGN(D_003D3368, 64);
        if (D_003D0914 == 0) {
            D_003D0914 = func_00112598(0x8D0);
            if (D_003D0914 == 0) {
                format_deci2_debug_output(D_0041C020, 0x8D0);
                while (1)
                    ;
            }
        }
        format_deci2_debug_output(D_0041BEE8, 0x8D0, D_003D0914);
        D_003D0918 = ALIGN(D_003D0914, 64);
        D_003D3360 = func_00166F50(1, D_003D0910, D_003D0918, D_003D3364);
        if (D_003D3360 == 0) {
            format_deci2_debug_output(D_0041C068);
            while (1)
                ;
        }
        func_00167150(D_003D3360, func_0016D578, 0);
        func_00167160(D_003D3360, func_0016D5D8, 0);
        if (D_003D08EC == 0) {
            D_003D08F4 = D_003D08D0;
            D_003D08E8 = (D_003D08D0 << 10) + 64;
            D_003D08EC = func_00112598(D_003D08E8);
            if (D_003D08EC == 0) {
                format_deci2_debug_output(D_0041C090, D_003D08E8);
                while (1)
                    ;
            }
            format_deci2_debug_output(D_0041BEE8, D_003D08E8, D_003D08EC);
        }
        D_003D08F0 = ALIGN(D_003D08EC, 63);
        buffer[0] = D_003D08F4;
        buffer[1] = (s32)D_003D08F0;
        buffer[2] = D_003D08E8;
        func_00167438(10, buffer, 3, 0, 0);
    }
    D_003D090C++;
}
