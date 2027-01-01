#include "common.h"

void func_0016EF58(void);
void func_0016EF70(void);

void func_0016F290(void *arg0, s32 arg1, void *arg2)
{
    s32 (*temp_v0)(s32, s32);

    if ((*(s32 *)(arg2 + 4)) > 0) {
        if ((*(s32 *)(arg2)) != 0) {
            func_0016EF58();
            if (arg1 != 0) {
                if (arg1 != 1) {
                    (*(s32 *)(arg2 + 4)) = 0;
                    temp_v0 = (*(s32(**)(s32, s32))(arg0 + 0x1C));
                    (*(s32 *)(arg2)) = 0;
                    if (temp_v0 != 0) {
                        temp_v0((*(s32 *)(arg0 + 0x20)), -3);
                    }
                }
            }
            func_0016EF70();
        }
    }
}
