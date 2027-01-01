#include "common.h"

extern const u8 D_0041C924;
extern const char D_0041C888[];
extern const char *volatile D_00439488;

void func_00176B20(void);
void func_00176FF8(void);
void func_0017C4D0(s32, s32, s32);
void func_0017C488(void);

void func_0017C3F8(s32 arg0, s32 arg1, s32 arg2)
{
    do {
        if (D_0041C924 != 4)
            for (;;)
                ((void (*)(void)) - 1)();
    } while (0);
    D_00439488 = D_0041C888;
    func_00176B20();
    func_00176FF8();
    func_0017C4D0(arg0, arg1, arg2);
    func_0017C488();
}
