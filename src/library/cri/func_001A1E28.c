#include "common.h"

void func_001A1DF8(void *);

void func_001A1E28(s32 arg0, void *arg1)
{
    s32 i;

    for (i = 0; i < arg0; i++) {
        func_001A1DF8(((u8 *)(arg1) + i * 0x10));
    }
}
