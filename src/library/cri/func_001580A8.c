#include "common.h"

extern volatile s64 D_003BC568;
extern volatile s64 D_003BC570;
extern volatile s64 D_003BC508;
extern volatile s32 D_003BC4EC;

void func_00171C98(void);
void func_001585D8(void);
void ExitDeleteThread(void);

void func_001580A8(void)
{
    while (D_003BC568 == 0) {
        D_003BC508++;
        D_003BC4EC = 1;
        func_00171C98();
        D_003BC4EC = 0;
        func_001585D8();
    }
    D_003BC570 = 1;
    ExitDeleteThread();
}
