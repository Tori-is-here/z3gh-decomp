#include "m2c_prelude.h"

extern void (*D_004212F0[4])(s32);

void func_0021A520(s32 arg0, s32 arg1) {
    if ((arg0 >= 0) && (arg0 < 4)) {
        D_004212F0[arg0](arg1);
    }
}
