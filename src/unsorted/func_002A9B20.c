#include "m2c_prelude.h"

M2C_UNK func_0029EB90();
M2C_UNK func_0029F170();
M2C_UNK func_0029F180();
M2C_UNK set_global_flag_001F35C0();
extern s32 D_00427CB0;
extern s32 D_00427CB4;

s32 func_002A9B20(void) {
    func_0029EB90(0, 0);
    set_global_flag_001F35C0();
    if (D_00427CB0 != -1) {
        func_0029F180(D_00427CB0);
        D_00427CB0 = -1;
    }
    if (D_00427CB4 != -1) {
        func_0029F170(D_00427CB4);
        D_00427CB4 = -1;
    }
    return 1;
}
