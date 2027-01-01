/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_001246A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _memalign_r: from https://github.com/kira-502/dotr-decomp (src/sdk/newlib_2.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

void _free_r(s32 self, void *mem);
void *_malloc_r(s32 reent_ptr, s32 bytes);
void __malloc_lock(s32 r);
s32 __malloc_unlock(s32 r);
typedef struct ma_chunk {
    u32 prev_size;
    u32 size;
    struct ma_chunk *fd;
    struct ma_chunk *bk;
} ma_chunk;
void *func_00124908(s32 reent_ptr, s32 alignmentIn, s32 bytesIn)
{
    u32 alignment = alignmentIn;
    u32 bytes = bytesIn;
    u32 nb;
    char *m;
    ma_chunk *p;
    char *brk;
    ma_chunk *newp;
    u32 newsize;
    u32 leadsize;
    ma_chunk *remainder;
    long remainder_size;
    if (alignment <= 16)
        return (void *)_malloc_r(reent_ptr, bytes);
    if (alignment < 16)
        alignment = 16;
    nb = (((unsigned long)((bytes) + (4 + 15)) < (unsigned long)(16 + 15)) ? 16
                                                                           : (((bytes) + (4 + 15)) & ~(15)));
    m = (char *)_malloc_r(reent_ptr, nb + alignment + 16);
    if (m == 0)
        return 0;
    __malloc_lock(reent_ptr);
    p = ((ma_chunk *)((char *)(m)-8));
    if ((((unsigned long)(m)) % alignment) == 0) {
    } else {
        brk = (char *)((ma_chunk *)((char *)(((unsigned long)(m + alignment - 1)) & -alignment) - 8));
        if ((long)(brk - (char *)(p)) < (long)16)
            brk = brk + alignment;
        newp = (ma_chunk *)brk;
        leadsize = brk - (char *)(p);
        newsize = ((p)->size & ~(0x1 | 0x2)) - leadsize;
        ((newp)->size = (newsize | 0x1));
        (((ma_chunk *)(((char *)(newp)) + (newsize)))->size |= 0x1);
        ((p)->size = (((p)->size & 0x1) | (leadsize)));
        _free_r(reent_ptr, (s32)((void *)((char *)(p) + 8)));
        p = newp;
    }
    remainder_size = (sizeof(long) > sizeof(u32) && ((p)->size & ~(0x1 | 0x2)) < nb
                          ? -(long)(nb - ((p)->size & ~(0x1 | 0x2)))
                          : (long)(((p)->size & ~(0x1 | 0x2)) - nb));
    if (remainder_size >= (long)16) {
        remainder = ((ma_chunk *)(((char *)(p)) + (nb)));
        ((remainder)->size = (remainder_size | 0x1));
        ((p)->size = (((p)->size & 0x1) | (nb)));
        _free_r(reent_ptr, (s32)((void *)((char *)(remainder) + 8)));
    }
    __malloc_unlock(reent_ptr);
    return ((void *)((char *)(p) + 8));
}
