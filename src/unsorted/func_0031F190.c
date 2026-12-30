#include "m2c_prelude.h"

typedef struct Listing {
    u8 *source;
    s32 filter;
    s32 count;
    u8 *entries;
} Listing;
extern char D_00427830[];
extern s32 func_0031E360(void *, s32, void *);
extern s32 func_0031E970(void *, void *, s32);
extern void func_0031E1F0();
extern void func_0031E410(void *);
extern void func_00126AD0(void *, s32, s32, void *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
Listing *func_0031F190(u8 *source, s32 filter)
{
    Listing *listing;
    s32 size;

    if (!source)
        return 0;
    size = func_0031E360(*(void **)(source + 8), filter, 0) * 0x50 + 0x10;
    listing = allocate_pool_block(size, 0, D_00427830, 0xAA);
    memset(listing, 0, size);
    listing->source = source;
    listing->filter = filter;
    listing->entries = (u8 *)(listing + 1);
    func_0031E970(*(void **)(source + 8), listing, 0);
    func_00126AD0(listing->entries, listing->count, 0x50, func_0031E1F0);
    func_0031E410(listing);
    return listing;
}
