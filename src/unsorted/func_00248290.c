#include "m2c_prelude.h"

M2C_UNK clear_async_read_runtime_config();
M2C_UNK memset_00125858();
extern u8 D_00542320[0x110];
extern u8 D_00542430[0x3D4];

void func_00248290(void) {
    clear_async_read_runtime_config();
    memset_00125858(&D_00542430, 0, 0x3D4);
    memset_00125858(&D_00542320, 0, 0x110);
}
