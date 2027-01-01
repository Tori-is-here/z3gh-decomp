/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_00126B70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _realloc_r: from https://github.com/nathanialf/ico-pc (sce/libc/stdlib/reallocr.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

void *memcpy(void *dst, const void *src, unsigned int n);
typedef struct {
    unsigned char *base;
    int size;
} Sbuf;
struct Reent;
typedef struct Glue {
    struct Glue *next;
    int niobs;
    struct Fil *iobs;
} Glue;
typedef struct Fil {
    unsigned char *p;
    int r;
    int w;
    short flags;
    short file;
    Sbuf bf;
    int lbfsize;
    void *cookie;
    int (*read)(void *cookie, char *buf, int n);
    int (*write)(void *cookie, const char *buf, int n);
    long (*seek)(void *cookie, long off, int whence);
    int (*close)(void *cookie);
    Sbuf ub;
    unsigned char *up;
    int ur;
    unsigned char ubuf[3];
    unsigned char nbuf[1];
    Sbuf lb;
    int blksize;
    int offset;
    struct Reent *data;
} Fil;
struct _Bigint {
    struct _Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    unsigned int _x[1];
};
typedef struct Reent {
    int err;
    Fil *in, *out, *errs;
    int inc;
    char emergency[25];
    int current_category;
    const char *current_locale;
    int sdidinit;
    void *cleanup;
    struct _Bigint *result;
    int result_k;
    struct _Bigint *p5s;
    struct _Bigint **freelist;
    int cvtlen;
    char *cvtbuf;
    unsigned int rand_next;
    char *strtok_last;
    char pad060[0x178];
    Glue glue;
    Fil sf[3];
} Reent;
void *_malloc_r(struct Reent *reent_ptr, int bytes);
void _free_r(struct Reent *reent_ptr, void *mem);
typedef struct _Bigint _Bigint;
typedef unsigned int INTERNAL_SIZE_T;
struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
extern struct malloc_chunk *D_003A6658[];
void __malloc_lock(Reent *ptr);
void __malloc_unlock(Reent *ptr);
void *func_001275A0(Reent *reent_ptr, void *oldmem, unsigned int bytes)
{
    INTERNAL_SIZE_T nb;
    mchunkptr oldp;
    INTERNAL_SIZE_T oldsize;
    mchunkptr newp;
    INTERNAL_SIZE_T newsize;
    void *newmem;
    mchunkptr next;
    INTERNAL_SIZE_T nextsize;
    mchunkptr prev;
    INTERNAL_SIZE_T prevsize;
    mchunkptr remainder;
    INTERNAL_SIZE_T remainder_size;
    mchunkptr bck;
    mchunkptr fwd;
    if (oldmem == 0)
        return _malloc_r(reent_ptr, bytes);
    __malloc_lock(reent_ptr);
    newp = oldp = ((mchunkptr)((char *)(oldmem)-2 * (sizeof(INTERNAL_SIZE_T))));
    newsize = oldsize = ((oldp)->size & ~(0x3));
    nb = (((long)((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) <
           (long)((sizeof(struct malloc_chunk)) + (16 - 1)))
              ? (((sizeof(struct malloc_chunk)) + (16 - 1)) & ~((16 - 1)))
              : (((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) & ~((16 - 1))));
    if ((long)(oldsize) < (long)(nb)) {
        next = ((mchunkptr)(((char *)(oldp)) + (oldsize)));
        if (next == (((mchunkptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) ||
            !((((mchunkptr)(((char *)(next)) + ((next)->size & ~0x1)))->size) & 0x1)) {
            nextsize = ((next)->size & ~(0x3));
            if (next ==
                (((mchunkptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd)) {
                if ((long)(nextsize + newsize) >= (long)(nb + (sizeof(struct malloc_chunk)))) {
                    newsize += nextsize;
                    (((mchunkptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) =
                        ((mchunkptr)(((char *)(oldp)) + (nb)));
                    (((((mchunkptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))
                         ->size = ((newsize - nb) | 0x1));
                    ((oldp)->size = (((oldp)->size & 0x1) | (nb)));
                    __malloc_unlock(reent_ptr);
                    return ((void *)((char *)(oldp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                }
            } else if (((long)(nextsize + newsize) >= (long)(nb))) {
                {
                    bck = next->bk;
                    fwd = next->fd;
                    fwd->bk = bck;
                    bck->fd = fwd;
                };
                newsize += nextsize;
                goto split;
            }
        } else {
            next = 0;
            nextsize = 0;
        }
        if (!((oldp)->size & 0x1)) {
            prev = ((mchunkptr)(((char *)(oldp)) - ((oldp)->prev_size)));
            prevsize = ((prev)->size & ~(0x3));
            if (next != 0) {
                if (next ==
                    (((mchunkptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd)) {
                    if ((long)(nextsize + prevsize + newsize) >= (long)(nb + (sizeof(struct malloc_chunk)))) {
                        {
                            bck = prev->bk;
                            fwd = prev->fd;
                            fwd->bk = bck;
                            bck->fd = fwd;
                        };
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                        do {
                            INTERNAL_SIZE_T mcsz = (oldsize - (sizeof(INTERNAL_SIZE_T)));
                            if (mcsz <= 9 * sizeof(mcsz)) {
                                INTERNAL_SIZE_T *mcsrc = (INTERNAL_SIZE_T *)(oldmem);
                                INTERNAL_SIZE_T *mcdst = (INTERNAL_SIZE_T *)(newmem);
                                if (mcsz >= 5 * sizeof(mcsz)) {
                                    *mcdst++ = *mcsrc++;
                                    *mcdst++ = *mcsrc++;
                                    if (mcsz >= 7 * sizeof(mcsz)) {
                                        *mcdst++ = *mcsrc++;
                                        *mcdst++ = *mcsrc++;
                                        if (mcsz >= 9 * sizeof(mcsz)) {
                                            *mcdst++ = *mcsrc++;
                                            *mcdst++ = *mcsrc++;
                                        }
                                    }
                                }
                                *mcdst++ = *mcsrc++;
                                *mcdst++ = *mcsrc++;
                                *mcdst = *mcsrc;
                            } else
                                memcpy(newmem, oldmem, mcsz);
                        } while (0);
                        (((mchunkptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))
                             ->fd) = ((mchunkptr)(((char *)(newp)) + (nb)));
                        (((((mchunkptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))
                               ->fd))
                             ->size = ((newsize - nb) | 0x1));
                        ((newp)->size = (((newp)->size & 0x1) | (nb)));
                        __malloc_unlock(reent_ptr);
                        return newmem;
                    }
                } else if (((long)(nextsize + prevsize + newsize) >= (long)(nb))) {
                    {
                        bck = next->bk;
                        fwd = next->fd;
                        fwd->bk = bck;
                        bck->fd = fwd;
                    };
                    {
                        bck = prev->bk;
                        fwd = prev->fd;
                        fwd->bk = bck;
                        bck->fd = fwd;
                    };
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                    do {
                        INTERNAL_SIZE_T mcsz = (oldsize - (sizeof(INTERNAL_SIZE_T)));
                        if (mcsz <= 9 * sizeof(mcsz)) {
                            INTERNAL_SIZE_T *mcsrc = (INTERNAL_SIZE_T *)(oldmem);
                            INTERNAL_SIZE_T *mcdst = (INTERNAL_SIZE_T *)(newmem);
                            if (mcsz >= 5 * sizeof(mcsz)) {
                                *mcdst++ = *mcsrc++;
                                *mcdst++ = *mcsrc++;
                                if (mcsz >= 7 * sizeof(mcsz)) {
                                    *mcdst++ = *mcsrc++;
                                    *mcdst++ = *mcsrc++;
                                    if (mcsz >= 9 * sizeof(mcsz)) {
                                        *mcdst++ = *mcsrc++;
                                        *mcdst++ = *mcsrc++;
                                    }
                                }
                            }
                            *mcdst++ = *mcsrc++;
                            *mcdst++ = *mcsrc++;
                            *mcdst = *mcsrc;
                        } else
                            memcpy(newmem, oldmem, mcsz);
                    } while (0);
                    goto split;
                }
            }
            if (prev != 0 && (long)(prevsize + newsize) >= (long)nb) {
                {
                    bck = prev->bk;
                    fwd = prev->fd;
                    fwd->bk = bck;
                    bck->fd = fwd;
                };
                newp = prev;
                newsize += prevsize;
                newmem = ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                do {
                    INTERNAL_SIZE_T mcsz = (oldsize - (sizeof(INTERNAL_SIZE_T)));
                    if (mcsz <= 9 * sizeof(mcsz)) {
                        INTERNAL_SIZE_T *mcsrc = (INTERNAL_SIZE_T *)(oldmem);
                        INTERNAL_SIZE_T *mcdst = (INTERNAL_SIZE_T *)(newmem);
                        if (mcsz >= 5 * sizeof(mcsz)) {
                            *mcdst++ = *mcsrc++;
                            *mcdst++ = *mcsrc++;
                            if (mcsz >= 7 * sizeof(mcsz)) {
                                *mcdst++ = *mcsrc++;
                                *mcdst++ = *mcsrc++;
                                if (mcsz >= 9 * sizeof(mcsz)) {
                                    *mcdst++ = *mcsrc++;
                                    *mcdst++ = *mcsrc++;
                                }
                            }
                        }
                        *mcdst++ = *mcsrc++;
                        *mcdst++ = *mcsrc++;
                        *mcdst = *mcsrc;
                    } else
                        memcpy(newmem, oldmem, mcsz);
                } while (0);
                goto split;
            }
        }
        newmem = _malloc_r(reent_ptr, bytes);
        if (newmem == 0) {
            __malloc_unlock(reent_ptr);
            return 0;
        }
        if ((newp = ((mchunkptr)((char *)(newmem)-2 * (sizeof(INTERNAL_SIZE_T))))) ==
            ((mchunkptr)(((char *)(oldp)) + ((oldp)->size & ~0x1)))) {
            newsize += ((newp)->size & ~(0x3));
            newp = oldp;
            goto split;
        }
        do {
            INTERNAL_SIZE_T mcsz = (oldsize - (sizeof(INTERNAL_SIZE_T)));
            if (mcsz <= 9 * sizeof(mcsz)) {
                INTERNAL_SIZE_T *mcsrc = (INTERNAL_SIZE_T *)(oldmem);
                INTERNAL_SIZE_T *mcdst = (INTERNAL_SIZE_T *)(newmem);
                if (mcsz >= 5 * sizeof(mcsz)) {
                    *mcdst++ = *mcsrc++;
                    *mcdst++ = *mcsrc++;
                    if (mcsz >= 7 * sizeof(mcsz)) {
                        *mcdst++ = *mcsrc++;
                        *mcdst++ = *mcsrc++;
                        if (mcsz >= 9 * sizeof(mcsz)) {
                            *mcdst++ = *mcsrc++;
                            *mcdst++ = *mcsrc++;
                        }
                    }
                }
                *mcdst++ = *mcsrc++;
                *mcdst++ = *mcsrc++;
                *mcdst = *mcsrc;
            } else
                memcpy(newmem, oldmem, mcsz);
        } while (0);
        _free_r(reent_ptr, oldmem);
        __malloc_unlock(reent_ptr);
        return newmem;
    }
split:
    remainder_size = ((newsize < nb) ? -((long)(nb - newsize)) : (newsize - nb));
    ;
    if (remainder_size >= (long)(sizeof(struct malloc_chunk))) {
        remainder = ((mchunkptr)(((char *)(newp)) + (nb)));
        ((newp)->size = (((newp)->size & 0x1) | (nb)));
        ((remainder)->size = (remainder_size | 0x1));
        (((mchunkptr)(((char *)(remainder)) + (remainder_size)))->size |= 0x1);
        _free_r(reent_ptr, ((void *)((char *)(remainder) + 2 * (sizeof(INTERNAL_SIZE_T)))));
    } else {
        ((newp)->size = (((newp)->size & 0x1) | (newsize)));
        (((mchunkptr)(((char *)(newp)) + (newsize)))->size |= 0x1);
    }
    __malloc_unlock(reent_ptr);
    return ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
}
