#include "m2c_prelude.h"
extern u8 *volatile D_00427F38, *volatile D_00427F3C, *volatile D_00427F4C;
extern s32 D_00427F50, D_00427F58, D_00427F5C;
u8 *malloc_00124AD0(s32);
void initialize_pool_boundaries(u8 *);

void initialize_main_memory_pool(s32 size)
{
    u32 address;
    u8 *limit;
    s32 adjustment;
    D_00427F4C = malloc_00124AD0(size);
    address = (u32)D_00427F4C;
    if ((address & 0x3Fu) != 0) {
        adjustment = 0x40 - (address & 0x3Fu);
        address += (u32)adjustment;
        size -= adjustment;
    }
    address += 0x20u;
    size -= 0x40;
    D_00427F38 = (u8 *)address;
    if ((size & 0x3F) != 0)
        size -= size & 0x3F;

    {
        const u32 footer_base = (u32)D_00427F38 + 0x20u;
        limit = (u8 *)(footer_base + (u32)size);
        limit -= 0x40;
    }
    size -= 0x40;
    D_00427F3C = limit;
    D_00427F50 = size;
    initialize_pool_boundaries(limit);
    D_00427F5C = 0;
    D_00427F58 = 0;
}
