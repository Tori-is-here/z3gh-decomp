#include "m2c_prelude.h"

extern M2C_UNK *D_00427F60;
extern s32 D_00427F64;
extern M2C_UNK D_004357C0[];

void initialize_vu_matrix_state_stack(void) {
    D_00427F64 = 0;
    D_00427F60 = D_004357C0;
}
