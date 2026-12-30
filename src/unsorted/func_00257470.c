#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *D_00427A64;
void func_00257470(void *first, void *second)
{
    vu_copy(D_00427A64, first);
    vu_copy(D_00427A64 + 0x10, second);
}
