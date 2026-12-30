#include "m2c_prelude.h"

M2C_UNK func_002B0940();
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s32 D_004281F8;
extern s8 D_0046A5B1[];

void func_001F1FB0(s32 arg0)
{
    int new_var;
    switch (*D_0046A5B1) {
        new_var = -1;
    case 1:
        if (arg0 == 2) {
            if (D_004281F0 == -1) {
                D_004281F0 = 5;
            } else {
                D_004281F4 = 5;
            }
            D_004281F8 = 0;
            break;
        }
        if (arg0 == -1) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0xA;
            } else {
                D_004281F4 = 0xA;
            }
            D_004281F8 = 0;
            break;
        }
        func_002B0940(new_var);
        if (D_004281F0 == -1) {
            D_004281F0 = 8;
        } else {
            D_004281F4 = 8;
        }
        D_004281F8 = 0;
        break;

    case 2:
        if (arg0 != 2) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0xE;
            } else {
                D_004281F4 = 0xE;
            }
            D_004281F8 = 1;
            break;
        }
        if (D_004281F0 == -1) {
            D_004281F0 = 5;
        } else {
            D_004281F4 = 5;
        }
        D_004281F8 = 0;
        break;

    case 3:
        if (arg0 != 2) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0x11;
            } else {
                D_004281F4 = 0x11;
            }
            D_004281F8 = arg0;
            break;
        }
        if (D_004281F0 == -1) {
            D_004281F0 = 5;
        } else {
            D_004281F4 = 5;
        }
        D_004281F8 = 0;
        break;

    case 4:
        if (arg0 != 2) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0x13;
            } else {
                D_004281F4 = 0x13;
            }
            D_004281F8 = 1;
            break;
        }
        if (D_004281F0 == -1) {
            D_004281F0 = 5;
        } else {
            D_004281F4 = 5;
        }
        D_004281F8 = 0;
        break;

    case 5:
        if (arg0 == -1) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0x13;
            } else {
                D_004281F4 = 0x13;
            }
            D_004281F8 = 3;
            break;
        }
        if (arg0 != 2) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0x13;
            } else {
                D_004281F4 = 0x13;
            }
            D_004281F8 = 2;
            break;
        }
        if (D_004281F0 == -1) {
            D_004281F0 = 5;
        } else {
            D_004281F4 = 5;
        }
        D_004281F8 = 0;
        break;

    case 6:
        if (arg0 == -1) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0x1A;
            } else {
                D_004281F4 = 0x1A;
            }
            D_004281F8 = 0;
            break;
        }
        if (arg0 != 2) {
            if (D_004281F0 == -1) {
                D_004281F0 = 0x18;
            } else {
                D_004281F4 = 0x18;
            }
            D_004281F8 = 0;
            break;
        }
        if (D_004281F0 == -1) {
            D_004281F0 = 5;
        } else {
            D_004281F4 = 5;
        }
        D_004281F8 = 0;

    default:
        break;
    }
}
