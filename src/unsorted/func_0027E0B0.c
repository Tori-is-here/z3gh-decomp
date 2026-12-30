#include "m2c_prelude.h"

M2C_UNK func_0027BF80();
s32 func_00289170();
M2C_UNK func_002891A0();
extern void func_0027E1C0(void);
extern void *D_004283AC;

void func_0027E0B0(void *arg0) {
    void (*var_v0)(void);

    M2C_FIELD(D_004283AC, s32 *, 0xA0) = (s32) (M2C_FIELD(D_004283AC, s32 *, 0xA0) + 1);
    M2C_FIELD(D_004283AC, s32 *, 0x100) = (s32) (M2C_FIELD(D_004283AC, s32 *, 0x100) + 1);
    M2C_FIELD(D_004283AC, s32 *, 0x130) = (s32) (M2C_FIELD(D_004283AC, s32 *, 0x130) + 1);
    M2C_FIELD(D_004283AC, s32 *, 0x190) = (s32) (M2C_FIELD(D_004283AC, s32 *, 0x190) + 1);
    M2C_FIELD(D_004283AC, s32 *, 0xD0) = (s32) (M2C_FIELD(D_004283AC, s32 *, 0xD0) + 1);
    func_0027BF80();
    if (func_00289170() == 8) {
        var_v0 = func_0027E1C0;
        *((void (**)(void))((u8 *)arg0 + 0x1c)) = var_v0 == 0 ? 0 : var_v0;
        func_002891A0();
    }
}
