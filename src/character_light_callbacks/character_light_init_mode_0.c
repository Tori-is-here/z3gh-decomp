#include "m2c_prelude.h"
#include "vu_inline.h"

void character_light_init_mode_0(void *arg0, void *arg1)
{
    u8 *dst;
    *((s32 *)(((s8 *)arg0) + 4)) = 0;
    if (*((s32 *)(((s8 *)arg1) + 0x20)) != 0) {
        *((s32 *)(((s8 *)arg0) + 0xC)) = 1;
        return;
    }
    *((s32 *)(((s8 *)arg0) + 0xC)) = 0;
    dst = *((u8 **)arg0);
    dst = dst + 0x10;
    vu_copy(dst, ((u8 *)arg1) + 0x10);
}
