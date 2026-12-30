#include "m2c_prelude.h"

M2C_UNK func_002F3C90();
extern void *D_00428538;
extern void func_002F3C20();

void func_002F4700(void) {
    void *temp_s0;

    temp_s0 = D_00428538;
    func_002F3C90(0, 2);
    M2C_FIELD(temp_s0, void **, 0x24) = (void *)&func_002F3C20;
}
