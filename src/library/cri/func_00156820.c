#include "common.h"

s32 func_001559C8(s32, s32, s32, s32, s32);
s32 ADXF_Stop(void *);
void func_0015E0F8(void *);
void func_0015DFB0(s8 *);
void *memset(void *, s32, u32);

void func_00156820(s32 arg0)
{
    s8 *temp_s0;

    func_001559C8(3, 0, arg0, -1, -1);
    if (arg0 != 0) {
        if ((*(s8 *)((u8 *)arg0 + 1)) == 2) {
            ADXF_Stop((void *)arg0);
        }
        temp_s0 = (*(s8 **)((u8 *)arg0 + 4));
        if (temp_s0 != NULL) {
            (*(s8 *)((u8 *)arg0 + 0)) = 0;
            (*(s8 **)((u8 *)arg0 + 4)) = NULL;
            func_0015E0F8(temp_s0);
            func_0015DFB0(temp_s0);
        }
        memset((void *)arg0, 0, 0x44U);
        func_001559C8(3, 1, arg0, -1, -1);
    }
}
