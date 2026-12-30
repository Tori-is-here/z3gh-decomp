#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of initialize_sound_rpc_transfer (.L001433C0). */

M2C_UNK func_00117B68();
M2C_UNK printf_00126A60();
s32 sceSifBindRpc();
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern M2C_UNK D_00416B80[];
extern M2C_UNK D_00416BA0[];
extern s32 D_00427FA0;
extern s32 D_00427FA8;
extern M2C_UNK D_004361C0[];
extern M2C_UNK D_004363C0[];
extern s32 D_004363E4[];

void initialize_sound_rpc_transfer(void) {
    if (sceSifBindRpc(&(*D_004363C0), 0x11, 0) < 0) {
        printf_00126A60(&(*D_00416B80));
loop_2:
        goto loop_2;
    }
    if ((*D_004363E4) == 0) {
        printf_00126A60(&(*D_00416B80));
loop_6:
        goto loop_6;
    }
    if (sceSifCallRpc(&(*D_004363C0), 1, 0, 0, 0, 0, 0, 0, 0) < 0) {
        printf_00126A60(&(*D_00416BA0));
loop_10:
        goto loop_10;
    }
    func_00117B68();
    D_00427FA8 = 0;
    D_00427FA0 = (s32) &(*D_004361C0) | 0x20000000;
}
