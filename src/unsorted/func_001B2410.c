#include "m2c_prelude.h"

extern s8 D_0046A5B0[], D_0046A5D5[];
extern void func_001B2EC0(void);
extern void func_001F1FB0(s32);
extern void func_001F3610(void);
extern s32 D_00428164;
void func_001B2410(void)
{
    switch (*D_0046A5B0) {
    case 9:
        *D_0046A5D5 = 0;
        break;
    case 15:
        *D_0046A5D5 = 1;
        break;
    case 18:
        *D_0046A5D5 = 2;
        break;
    case 20:
    case 21:
        *D_0046A5D5 = 3;
        break;
    case 25:
        *D_0046A5D5 = 6;
        break;
    }
    func_001B2EC0();
    func_001F1FB0(D_00428164);
    func_001F3610();
}
