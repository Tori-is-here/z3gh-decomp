#include "common.h"

typedef struct File {
    s8 unknown_00;
    s8 unknown_01;
    s8 state;
    s8 pad_03;
    s32 stopped;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    u8 unknown_14[0x20];
    s32 error;
} File;

extern const char D_0041A568[];
extern volatile s32 D_003C7DEC;
extern volatile s32 D_003C7DF0;
extern volatile s32 D_003C7DF4;

void func_001661B8(s32);
s32 func_00119998(void);
void format_deci2_debug_output(const char *, ...);
s32 func_00118B60(s32);
s32 func_00119598(s32, s32, s32, u8 *);
s32 func_00165870(File *);

void func_00165980(File *arg0)
{
    s32 result;

    if (arg0->stopped == 1) {
        switch (arg0->state) {
        case 2:
            func_001661B8(0x1600);
            result = func_00119998();
            func_001661B8(0x1601);
            if (result == 0)
                format_deci2_debug_output(D_0041A568, D_003C7DEC);
            func_001661B8(0x1700);
            func_00118B60(0);
            func_001661B8(0x1701);
            arg0->state = 0;
            D_003C7DF4++;
            break;
        case 1:
        case 3:
        case 9:
            arg0->state = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        arg0->stopped = 0;
    }
    if (arg0->state == 1) {
        func_001661B8(0x1800);
        result = func_00119598(arg0->unknown_08, arg0->unknown_0C, arg0->unknown_10, arg0->unknown_14);
        func_001661B8(0x1801);
        if (result == 1) {
            D_003C7DF0++;
            arg0->state = 2;
        } else {
            arg0->state = 9;
            arg0->error = -1;
        }
    }
    if (arg0->state == 2) {
        func_001661B8(0x1900);
        result = func_00118B60(1);
        func_001661B8(0x1901);
        {
            s32 error = func_00165870(arg0);
            if (result == 0) {
                arg0->state = error == 1 ? 9 : 3;
                D_003C7DF4++;
            }
        }
    }
}
