#include "m2c_prelude.h"

extern void func_002BE920();

void func_002BEA30(void *arg0, s16 arg1, s16 arg2)
{
    void *var_v1;
    void *temp_t0;
    if (arg0 != NULL) {
        temp_t0 = *((void **)(((s8 *)arg0) + 0x30));
        var_v1 = &func_002BE920;
        *((s16 *)(((s8 *)temp_t0) + 0xB0)) = 0;
        *((s16 *)(((s8 *)temp_t0) + 0xB8)) = (s16)(*((s16 *)(((s8 *)temp_t0) + 0xB4)));
        *((s16 *)(((s8 *)temp_t0) + 0xBA)) = (s16)(*((s16 *)(((s8 *)temp_t0) + 0xB6)));
        *((s16 *)(((s8 *)temp_t0) + 0xB4)) = arg1;
        *((s16 *)(((s8 *)temp_t0) + 0xB6)) = arg2;
        if (&func_002BE920 == 0)
            var_v1 = 0;
        else
            var_v1 = &func_002BE920;
        *((void **)(((s8 *)arg0) + 0x1C)) = var_v1;
    }
}
