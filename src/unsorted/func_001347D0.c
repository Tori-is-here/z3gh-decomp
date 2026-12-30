#include "m2c_prelude.h"

extern f32 D_00427924;
extern f32 D_00427928;
extern f32 D_0042792C;

void func_001347D0(f32 fparg0, f32 fparg1) {
    D_00427924 = fparg0;
    D_00427928 = fparg1;
    D_0042792C = 255.0f / (fparg1 - fparg0);
}
