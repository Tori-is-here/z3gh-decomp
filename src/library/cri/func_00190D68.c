#include "common.h"

void func_00190E38(u8 *, u8 *);

u8 *func_00190D68(u8 *arg0, u8 *arg1, s32 arg2)
{
    while (arg2 >= 4) {
        if (arg1[0] == 0xFF && (arg1[1] & 0xF8) == 0xF8) {
            func_00190E38(arg0, arg1);
            if (arg0[0] != 0 && arg0[2] != 15 && arg0[3] != 3)
                return arg1;
        }
        arg1++;
        arg2--;
    }
    return NULL;
}
