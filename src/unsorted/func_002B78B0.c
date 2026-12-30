#include "m2c_prelude.h"

void release_file_request(void *, s32);
void release_file_work_reference(void *);
extern u8 D_00560150[];

s32 func_002B78B0(u8 *arg0, s32 *arg1)
{
    s32 *p = *((s32 **)arg0);
    u8 *new_var[2];
    s32 s4;
    u8 *s1 = *((u8 **)(arg0 + 0x1C));
    if (*((s16 *)(s1 + 4)) != 3) {
        return 3;
    }
    *((s32 *)(arg0 + 0x10)) = 0;
    new_var[1] = *((u8 **)(s1 + 0x40));
    s4 = *((s32 *)(new_var[1] + 0x50));
    new_var[0] = D_00560150 + *p * 0x8380 + *arg1 * 0x20E0;
    if (*((void **)(new_var[0] + 8)) != 0) {
        release_file_work_reference(*((void **)(new_var[0] + 8)));
    }
    *((u8 **)(new_var[0] + 8)) = new_var[1];
    *((s32 *)(new_var[0] + 0x24)) = s4;
    *((u8 **)(s1 + 0x40)) = 0;
    release_file_request(s1, 0);
    if (*((void **)(arg0 + 0x18)) != 0) {
        release_file_request(*((void **)(arg0 + 0x18)), 0);
    }
    *((void **)(arg0 + 0x18)) = 0;
    *((void **)(arg0 + 0x1C)) = 0;
    return 1;
}
