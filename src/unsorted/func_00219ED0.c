#include "m2c_prelude.h"

M2C_UNK memset_00125858();
typedef struct {
    u32 x[11];
} S217D70;
extern M2C_UNK (*D_004212E0[])(S217D70 *);

s32 func_00219ED0(void)
{
    S217D70 sp40;
    S217D70 sp10;
    memset_00125858(&sp40, 0, 0x2C);
    sp10 = sp40;
    D_004212E0[0](&sp10);
    return 1;
}
