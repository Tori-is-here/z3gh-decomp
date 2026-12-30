#include "m2c_prelude.h"
#include <stdint.h>

extern u8 D_00409190[], D_00409310[], D_00409490[], D_00409610[];

/* Retail callers pass a literal bank in [0, 3]. */
void *func_00244F20(u32 slot, s32 bank)
{
    void *address;
    switch (bank) {
    case 0: address = (void *)((uintptr_t)D_00409190 + ((slot * 3u) << 6)); break;
    case 1: address = (void *)((uintptr_t)D_00409310 + ((slot * 3u) << 6)); break;
    case 2: address = (void *)((uintptr_t)D_00409490 + ((slot * 3u) << 6)); break;
    case 3: address = (void *)((uintptr_t)D_00409610 + ((slot * 3u) << 6));
    }
    return address;
}
