#include "m2c_prelude.h"

void func_002DD290(void);
void func_002DEEA0(void);
void func_002E0270(void);
void func_002E0970(void);
void func_002E10E0(void);
extern u8 *g_mode_reset_word_00428500;

extern void func_002DC1B0();
void func_002E1450(void)
{
    switch (*((u32 *)(g_mode_reset_word_00428500 + 0x3a4))) {
    case 0:
        func_002E10E0();
        break;

    case 1:
        func_002E0970();
        break;

    case 2:
        func_002E0270();
        break;

    case 3:
        func_002DEEA0();
        break;

    case 4:
        func_002DD290();
        break;

    case 5:
        func_002DC1B0();
        break;

    case 6:
        break;
    }
}
