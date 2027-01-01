#include "common.h"

s32 func_00162F40(void *, u32, u32, u32, u32);
void func_00162FA0(u8 *);

void func_001526D0(void *arg0, s32 arg1)
{
    u32 temp_a3;
    u8 *temp_s0;
    void *temp_v1;

    temp_v1 = arg0 + 0x48;
    temp_s0 = (*(u8 **)((u8 *)arg0 + 8));
    temp_a3 = (*(s32 *)((u8 *)temp_v1 + 0x14)) + ((*(s32 *)((u8 *)temp_v1 + 0x20)) * 2);
    func_00162F40(temp_s0, (*(u32 *)((u8 *)arg0 + 0x48)), arg1 * 2, temp_a3,
                  temp_a3 + ((*(s32 *)((u8 *)temp_v1 + 0x1C)) * 2));
    func_00162FA0(temp_s0);
}
