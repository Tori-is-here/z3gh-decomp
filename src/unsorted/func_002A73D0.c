#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_0042847C;

void func_002A73D0(s32 arg0, s32 arg1, s32 arg2)
{
    {
        u8 *w = D_0042847C;
        void *vp_0 = (*((u8 ***)(w + 0x48)))[arg0] + arg1 * 0xE0 + 0x20;
        vu_copy(vp_0, (void *)arg2);
    }
}
