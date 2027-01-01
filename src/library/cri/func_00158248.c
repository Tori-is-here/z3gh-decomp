#include "common.h"

extern volatile s64 D_003BC588;
extern volatile s64 D_003BC590;
extern volatile s64 D_003BC518;
extern volatile s32 D_003BC4F0;
extern u16 D_003BC5C4;

s32 func_00171CE0(void);
void func_001585D8(void);
void ExitDeleteThread(void);

#define GS_BGCOLOR (*(volatile s64 *)0x120000E0)

void func_00158248(void)
{
    while (D_003BC588 == 0) {
        D_003BC518++;
        D_003BC4F0 = 1;
        if (D_003BC5C4 != 0)
            GS_BGCOLOR = D_003BC5C4;
        func_00171CE0();
        if (D_003BC5C4 != 0)
            GS_BGCOLOR = 0;
        D_003BC4F0 = 0;
        func_001585D8();
    }
    D_003BC590 = 1;
    ExitDeleteThread();
}
