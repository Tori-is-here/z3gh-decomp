#include "m2c_prelude.h"

M2C_UNK func_002AFE70();
extern M2C_UNK (*D_0041F95C[])();
extern u8 *g_render_data_base;

s32 func_001B26F0(void) {
    s16 temp_v1;
    u8 *temp_s0;

    temp_s0 = g_render_data_base;
    if (temp_s0 == NULL) {
        return 0;
    }
    func_002AFE70();
    M2C_FIELD(temp_s0, s8 *, 0x8AED) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x8AEE) = 1;
    M2C_FIELD(temp_s0, s16 *, 0x8988) = -1;
    M2C_FIELD(temp_s0, s16 *, 0x8984) = 0;
    temp_v1 = M2C_FIELD(temp_s0, s16 *, 0x7E2);
    switch (temp_v1) {                              /* irregular */
    case 0:
        D_0041F95C[0]();
        break;
    case 5:
        D_0041F95C[0]();
        break;
    }
    return 0;
}
