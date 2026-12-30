#include "m2c_prelude.h"

M2C_UNK func_003142D0();
M2C_UNK func_00315790();
M2C_UNK func_00316C60();
M2C_UNK func_0031C640();
extern u8 D_00578810[];

void prepare_then_dispatch_scene_runtime_mode(void)
{
    func_0031C640();
    switch (*D_00578810) {
    case 0:
        func_003142D0();
        return;

    case 1:
        func_00315790();
        return;

    case 2:
        func_00316C60();
    }
}
