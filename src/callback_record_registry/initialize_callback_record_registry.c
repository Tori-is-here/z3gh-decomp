#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern s32 D_0042821C;
extern M2C_UNK D_004C7230[];
extern M2C_UNK D_004D2230[];
extern M2C_UNK D_004D2630[];
extern M2C_UNK D_004D2654[4];
extern M2C_UNK D_004D26E0[];
extern M2C_UNK D_004D2708[4];

void initialize_callback_record_registry(void) {
    D_0042821C = 0;
    memset_00125858(&(*D_004C7230), 0, 0xB000);
    memset_00125858(&(*D_004D2230), 0, 0x400);
    memset_00125858(&(*D_004D2630), 0, 0xB0);
    memset_00125858(&(*D_004D26E0), 0, 0xB0);
    D_004D2654[0] = (M2C_UNK)D_004D26E0;
    D_004D2708[0] = (M2C_UNK)D_004D2630;
}
