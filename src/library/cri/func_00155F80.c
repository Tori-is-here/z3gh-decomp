#include "common.h"

s32 ADXF_GetStat(s32);
void ADXF_Stop(s32);
void func_00155F30();
extern s32 D_003B9280;
extern s32 D_003B9284;

void func_00155F80(void)
{
    if ((D_003B9280 != 0) && (D_003B9284 >= 0)) {
        if (ADXF_GetStat(D_003B9280) != 1) {
            ADXF_Stop(D_003B9280);
        }
        func_00155F30();
    }
}
