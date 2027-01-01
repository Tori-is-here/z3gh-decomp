#include "common.h"

extern s32 D_003DEC18;
extern s32 D_003DEC1C;
extern volatile s32 D_0044AA68;

s32 func_001A4058(void);
void func_001A4068(void);
void func_001A48A0(void);
void func_001A4A30(void);
void func_001A36E8(void);

void func_001A3FE8(void)
{
    if (D_003DEC18 <= 0) {
        D_0044AA68 = func_001A4058();
        func_001A4068();
        func_001A48A0();
        func_001A4A30();
        func_001A36E8();
        D_003DEC1C = 0;
        D_003DEC18++;
    }
}
