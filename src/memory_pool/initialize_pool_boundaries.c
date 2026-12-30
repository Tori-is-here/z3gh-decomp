#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern void *D_00427F38;
extern void *D_00427F3C;
extern s32 D_00427F40;
extern s32 D_00427F44;
extern s32 D_00427F48;
extern s32 D_00427F50;
extern s32 D_00427F54;

void initialize_pool_boundaries(void) {
    memset_00125858(D_00427F38, 0, 0x20);
    M2C_FIELD(D_00427F38, s32 *, 0) = (s32) D_00427F50;
    M2C_FIELD(D_00427F38, void **, 0x18) = (void *) D_00427F3C;
    M2C_FIELD(D_00427F38, s32 *, 0x1C) = 0xD2ACD2AC;
    memset_00125858(D_00427F3C, 0, 0x20);
    M2C_FIELD(D_00427F3C, s32 *, 0) = 0xD2ACD2AC;
    M2C_FIELD(D_00427F3C, void **, 8) = (void *) D_00427F38;
    D_00427F40 = 0;
    D_00427F44 = 0;
    D_00427F48 = 0;
    D_00427F54 = 0;
}
