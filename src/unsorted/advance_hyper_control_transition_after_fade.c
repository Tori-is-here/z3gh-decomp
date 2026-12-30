#include "m2c_prelude.h"

M2C_UNK func_00298030();
M2C_UNK func_002A0EF0();
M2C_UNK func_002A12B0();
extern s32 D_0055EC64[];
extern u8 *D_0055ECC4[];
extern s32 D_0055ECF0[];
extern s32 D_0055ED24[];
extern void func_0029B730();

typedef struct { char pad[0x1C]; void (*fn)(); } Obj;
void advance_hyper_control_transition_after_fade(Obj *arg0)
{
    void (*var_v1)();
    short new_var;
    *((u32 *)(D_0055ECC4[0] + 0x11D0)) = *((u16 *)(D_0055ECC4[0] + 0x11D0));
    new_var = *((s16 *)D_0055ED24) * 0xF >> 4;
    *D_0055ED24 = *D_0055ED24;
    *D_0055ED24 = (u16)new_var;
    func_00298030();
    if (*D_0055EC64 == 0) {
        switch (*D_0055ECF0) {
        case 0:
            break;

        case 1:
            func_002A12B0(0x9100, 0x20000, 0);
            func_002A0EF0(0x9110, 0x20000, -1);
            break;

        case 2:
            func_002A12B0(0x9100, 0x20000, 1);
            func_002A0EF0(0x9110, 0x20000, -1);
            break;
        }

        var_v1 = &func_0029B730;
        arg0->fn = (var_v1 == 0) ? (0) : (var_v1);
    }
}
