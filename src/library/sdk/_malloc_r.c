/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/ico_mallocr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libc/stdlib/mallocr.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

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
typedef struct malloc_chunk *mbinptr;
extern mchunkptr D_003A6658[128 * 2 + 2];
void malloc_extend_top(Reent *reent_ptr, INTERNAL_SIZE_T nb);
void *_malloc_r(Reent *reent_ptr, int bytes)
{
    mchunkptr victim;
    INTERNAL_SIZE_T victim_size;
    int idx;
    mbinptr bin;
    mchunkptr remainder;
    long remainder_size;
    int remainder_index;
    unsigned long block;
    int startidx;
    mchunkptr fwd;
    mchunkptr bck;
    mbinptr q;

    INTERNAL_SIZE_T nb = (((long)((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) <
                           (long)((sizeof(struct malloc_chunk)) + (16 - 1)))
                              ? (((sizeof(struct malloc_chunk)) + (16 - 1)) & ~((16 - 1)))
                              : (((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) & ~((16 - 1))));

    __malloc_lock(reent_ptr);

    if ((nb < 512 - 8)) {
        idx = (((unsigned long)(nb)) >> 3);

        q = ((mbinptr)((char *)&(D_003A6658[2 * (idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));
        victim = ((q)->bk);

        if (victim != q) {
            victim_size = ((victim)->size & ~(0x3));
            {
                bck = victim->bk;
                fwd = victim->fd;
                fwd->bk = bck;
                bck->fd = fwd;
            };
            (((mchunkptr)(((char *)(victim)) + (victim_size)))->size |= 0x1);
            __malloc_unlock(reent_ptr);
            return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
        }

        idx += 2;

    } else {
        idx = ((((nb) >> 9) == 0)      ? ((nb) >> 3)
               : (((nb) >> 9) <= 4)    ? 56 + ((nb) >> 6)
               : (((nb) >> 9) <= 20)   ? 91 + ((nb) >> 9)
               : (((nb) >> 9) <= 84)   ? 110 + ((nb) >> 12)
               : (((nb) >> 9) <= 340)  ? 119 + ((nb) >> 15)
               : (((nb) >> 9) <= 1364) ? 124 + ((nb) >> 18)
                                       : 126);
        bin = ((mbinptr)((char *)&(D_003A6658[2 * (idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));

        for (victim = ((bin)->bk); victim != bin; victim = victim->bk) {
            victim_size = ((victim)->size & ~(0x3));
            remainder_size = ((victim_size < nb) ? -((long)(nb - victim_size)) : (victim_size - nb));
            ;

            if (remainder_size >= (long)(sizeof(struct malloc_chunk))) {
                --idx;
                break;
            }

            else if (remainder_size >= 0) {
                {
                    bck = victim->bk;
                    fwd = victim->fd;
                    fwd->bk = bck;
                    bck->fd = fwd;
                };
                (((mchunkptr)(((char *)(victim)) + (victim_size)))->size |= 0x1);
                __malloc_unlock(reent_ptr);
                return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
            }
        }

        ++idx;
    }

    if ((victim = (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd) !=
        (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))) {
        victim_size = ((victim)->size & ~(0x3));
        remainder_size = ((victim_size < nb) ? -((long)(nb - victim_size)) : (victim_size - nb));
        ;

        if (remainder_size >= (long)(sizeof(struct malloc_chunk))) {
            remainder = ((mchunkptr)(((char *)(victim)) + (nb)));
            ((victim)->size = (nb | 0x1));
            {
                (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd =
                    (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->bk =
                        remainder;
                remainder->fd = remainder->bk =
                    (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))));
            };
            ((remainder)->size = (remainder_size | 0x1));
            (((mchunkptr)((char *)(remainder) + (remainder_size)))->prev_size = (remainder_size));
            __malloc_unlock(reent_ptr);
            return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
        }

        ((((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd =
             (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->bk =
                 (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))));

        if (remainder_size >= 0) {
            (((mchunkptr)(((char *)(victim)) + (victim_size)))->size |= 0x1);
            __malloc_unlock(reent_ptr);
            return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
        }

        {
            if (victim_size < 512) {
                remainder_index = (((unsigned long)(victim_size)) >> 3);
                ((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) |=
                 ((unsigned long)1 << ((remainder_index) / 4)));
                bck = ((mbinptr)((char *)&(D_003A6658[2 * (remainder_index) + 2]) -
                                 2 * (sizeof(INTERNAL_SIZE_T))));
                fwd = bck->fd;
                victim->bk = bck;
                victim->fd = fwd;
                fwd->bk = bck->fd = victim;
            } else {
                remainder_index = ((((victim_size) >> 9) == 0)      ? ((victim_size) >> 3)
                                   : (((victim_size) >> 9) <= 4)    ? 56 + ((victim_size) >> 6)
                                   : (((victim_size) >> 9) <= 20)   ? 91 + ((victim_size) >> 9)
                                   : (((victim_size) >> 9) <= 84)   ? 110 + ((victim_size) >> 12)
                                   : (((victim_size) >> 9) <= 340)  ? 119 + ((victim_size) >> 15)
                                   : (((victim_size) >> 9) <= 1364) ? 124 + ((victim_size) >> 18)
                                                                    : 126);
                bck = ((mbinptr)((char *)&(D_003A6658[2 * (remainder_index) + 2]) -
                                 2 * (sizeof(INTERNAL_SIZE_T))));
                fwd = bck->fd;
                if (fwd == bck) {
                    ((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))
                          ->size) |= ((unsigned long)1 << ((remainder_index) / 4)));
                } else {
                    while (fwd != bck && victim_size < ((fwd)->size & ~(0x3)))
                        fwd = fwd->fd;
                    bck = fwd->bk;
                }
                victim->bk = bck;
                victim->fd = fwd;
                fwd->bk = bck->fd = victim;
            }
        };
    }

    if ((block = ((unsigned long)1 << ((idx) / 4))) <=
        (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size)) {
        if ((block &
             (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size)) == 0) {
            idx = (idx & ~(4 - 1)) + 4;
            block <<= 1;
            while (
                (block &
                 (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size)) ==
                0) {
                idx += 4;
                block <<= 1;
            }
        }

        for (;;) {
            startidx = idx;
            q = bin = ((mbinptr)((char *)&(D_003A6658[2 * (idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));

            do {
                for (victim = ((bin)->bk); victim != bin; victim = victim->bk) {
                    victim_size = ((victim)->size & ~(0x3));
                    remainder_size = ((victim_size < nb) ? -((long)(nb - victim_size)) : (victim_size - nb));
                    ;

                    if (remainder_size >= (long)(sizeof(struct malloc_chunk))) {
                        remainder = ((mchunkptr)(((char *)(victim)) + (nb)));
                        ((victim)->size = (nb | 0x1));
                        {
                            bck = victim->bk;
                            fwd = victim->fd;
                            fwd->bk = bck;
                            bck->fd = fwd;
                        };
                        {
                            (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))
                                ->fd = (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) -
                                                   2 * (sizeof(INTERNAL_SIZE_T)))))
                                           ->bk = remainder;
                            remainder->fd = remainder->bk = (((mbinptr)((char *)&(D_003A6658[2 * (1) + 2]) -
                                                                        2 * (sizeof(INTERNAL_SIZE_T)))));
                        };
                        ((remainder)->size = (remainder_size | 0x1));
                        (((mchunkptr)((char *)(remainder) + (remainder_size)))->prev_size = (remainder_size));
                        __malloc_unlock(reent_ptr);
                        return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
                    }

                    else if (remainder_size >= 0) {
                        (((mchunkptr)(((char *)(victim)) + (victim_size)))->size |= 0x1);
                        {
                            bck = victim->bk;
                            fwd = victim->fd;
                            fwd->bk = bck;
                            bck->fd = fwd;
                        };
                        __malloc_unlock(reent_ptr);
                        return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
                    }
                }

                bin = ((mbinptr)((char *)(bin) + 2 * sizeof(mbinptr)));

                if (idx < ((512 / 8) - 1)) {
                    bin = ((mbinptr)((char *)(bin) + 2 * sizeof(mbinptr)));
                    ++idx;
                }
            } while ((++idx & (4 - 1)) != 0);

            do {
                if ((startidx & (4 - 1)) == 0) {
                    (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) &=
                        ~block;
                    break;
                }
                --startidx;
                q = ((mbinptr)((char *)(q)-2 * sizeof(mbinptr)));
            } while (((q)->fd) == q);

            if ((block <<= 1) <=
                    (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) &&
                (block != 0)) {
                while (
                    (block & (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))
                                  ->size)) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else
                break;
        }
    }

    remainder_size =
        (((((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size &
           ~(0x3)) < nb)
             ? -((long)(nb -
                        (((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))
                               ->fd))
                             ->size &
                         ~(0x3))))
             : ((((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))
                     ->size &
                 ~(0x3)) -
                nb));
    ;
    if ((((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size &
         ~(0x3)) < nb ||
        remainder_size < (long)(sizeof(struct malloc_chunk))) {
        malloc_extend_top(reent_ptr, nb);
        remainder_size =
            (((((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size &
               ~(0x3)) < nb)
                 ? -((long)(nb -
                            (((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))
                                   ->fd))
                                 ->size &
                             ~(0x3))))
                 : ((((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))
                         ->size &
                     ~(0x3)) -
                    nb));
        ;
        if ((((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size &
             ~(0x3)) < nb ||
            remainder_size < (long)(sizeof(struct malloc_chunk))) {
            __malloc_unlock(reent_ptr);
            return 0;
        }
    }

    victim = (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd);
    ((victim)->size = (nb | 0x1));
    (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) =
        ((mchunkptr)(((char *)(victim)) + (nb)));
    (((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size =
         (remainder_size | 0x1));
    __malloc_unlock(reent_ptr);
    return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
}
