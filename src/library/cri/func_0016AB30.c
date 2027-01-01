#include "common.h"

extern s32 D_003CA510;

void func_0016AB30(s32 arg0)
{
    if (arg0 != 0) {
        if (arg0 == 1) {
            D_003CA510 = arg0;
            return;
        }
        /* Duplicate return node #5. Try simplifying control flow for better match */
        D_003CA510 = 0x8001;
        return;
    }
    D_003CA510 = 0x8001;
}
