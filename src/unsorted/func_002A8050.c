#include "m2c_prelude.h"

M2C_UNK func_00289620();
M2C_UNK func_002896C0();
M2C_UNK func_002898F0();
s32 func_002A7A50();
M2C_UNK retire_tcb_record();
extern void *D_00428480;

void func_002A8050(s32 arg0) {
    void *temp_s0;

    func_002898F0();
    func_002896C0();
    if (func_002A7A50(5) == 0) {
        temp_s0 = D_00428480;
        retire_tcb_record(arg0);
        M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
        func_00289620(0);
    }
}
