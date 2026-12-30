#include "m2c_prelude.h"

extern s32 D_0042825C;
extern s32 D_004DBF00[];

void func_0020C5C0(s32 arg0) {
    D_004DBF00[D_0042825C] = arg0;
    D_0042825C += 1;
    if (D_0042825C >= 0x800) {
        D_0042825C = 0;
    }
}
