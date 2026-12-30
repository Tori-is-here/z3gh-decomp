#include "m2c_prelude.h"

void func_002828A0(s32);
M2C_UNK reset_additional_mode_runtime_state();
extern s32 D_00427C40;
extern s32 D_00427C44;
extern s32 D_004283B8;

void func_00285650(void) {
    func_002828A0(1);
    D_004283B8 = 0;
    D_00427C40 = -1;
    D_00427C44 = -1;
    reset_additional_mode_runtime_state();
}
