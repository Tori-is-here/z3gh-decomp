#include "m2c_prelude.h"

M2C_UNK func_002F3C90();
extern void *D_00428538;
extern void func_002F3C20();

void func_002F4680(void) {
    void *temp_s0;

    temp_s0 = D_00428538;
    func_002F3C90(0, 4);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x24) = (void *)func_002F3C20;
}
