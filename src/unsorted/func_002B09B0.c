#include "m2c_prelude.h"
#include "vu_inline.h"

extern M2C_UNK D_0055FA60[];

void func_002B09B0(s32 arg0, s32 arg1)
{
    M2C_UNK *new_var;
    vu_copy(new_var = D_0055FA60, (void *)arg0);
    *((s32 *)(((s8 *)new_var) + 0x10)) = arg1;
}
