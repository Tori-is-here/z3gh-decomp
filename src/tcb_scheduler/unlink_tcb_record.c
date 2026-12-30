#include "m2c_prelude.h"

extern s32 D_00427FD0;
extern s32 D_00427FD8;
extern s32 D_00427FE0;
extern s32 D_00427FE8;

void unlink_tcb_record(u8 *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x24), u8 **, 0x28) = (u8 *) M2C_FIELD(arg0, u8 **, 0x28);
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x28), u8 **, 0x24) = (u8 *) M2C_FIELD(arg0, u8 **, 0x24);
    *(s32 *)(D_00427FE8 + (D_00427FD8 * 4)) = (int) (arg0);
    D_00427FD8 = (D_00427FD8 + 1) & (D_00427FE0 - 1);
    D_00427FD0 -= 1;
}
