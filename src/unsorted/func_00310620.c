#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
M2C_UNK memset_00125858();
extern s8 D_0046A5CA[];
extern s8 D_0046A5CB[];
extern M2C_UNK D_0057E940[];
extern s8 D_00584B92[];

void func_00310620(s32 arg0, s32 arg1)
{
    memset_00125858(&(*D_0057E940), 0, 0x6260);
    memcpy_001256A0(&(*D_0057E940), arg0, 0x5FD0);
    *D_0046A5CA = arg1;
    *D_0046A5CB = 0;
    if (arg1 < 3) {
        *D_00584B92 = arg1 + 3;
    } else {
        *D_00584B92 = 5;
    }
}
