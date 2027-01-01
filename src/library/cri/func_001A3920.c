#include "common.h"

void func_001A3920(void *arg0, u8 *arg1, u8 *arg2, u8 *arg3)
{
    void *temp_a0;

    temp_a0 = arg0 + 0x14;
    *arg1 = (*(u8 *)((u8 *)arg0 + 0x14));
    *arg2 = (*(u8 *)((u8 *)temp_a0 + 1));
    *arg3 = (*(u8 *)((u8 *)temp_a0 + 2));
}
