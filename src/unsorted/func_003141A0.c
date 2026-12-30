#include "m2c_prelude.h"

M2C_UNK func_002FA940();
M2C_UNK reset_additional_mode_runtime_state();
extern s32 D_00428568;

void func_003141A0(void) {
    D_00428568 = 0;
    reset_additional_mode_runtime_state();
    func_002FA940();
}
