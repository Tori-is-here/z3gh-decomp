#include "common.h"

void func_00158038(void);

s32 ExitDeleteThread();
extern volatile s64 D_003BC558;
extern volatile s64 D_003BC560;

void func_00158050(void)
{
    if (D_003BC558 == 0) {
        do {
            func_00158038();
        } while (D_003BC558 == 0);
    }
    D_003BC560 = 1;
    ExitDeleteThread();
}
