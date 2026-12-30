#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern s32 D_00428340;
extern M2C_UNK D_00543410[];
extern M2C_UNK D_00543450[];
extern M2C_UNK D_00543490[];
extern M2C_UNK D_005434D0[];

s32 func_00263D20(void) {
    D_00428340 = 0;
    memset_00125858(&(*D_00543410), 0, 0x40);
    memset_00125858(&(*D_00543450), 0, 0x40);
    memset_00125858(&(*D_00543490), 0, 0x40);
    memset_00125858(&(*D_005434D0), 0, 0x40);
    return 1;
}
