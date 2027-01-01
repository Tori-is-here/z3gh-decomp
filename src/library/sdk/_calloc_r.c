/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _calloc_r: from https://github.com/nathanialf/ico-pc (sce/libc/stdlib/callocr.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

void *memset(void *dst, int c, unsigned int n);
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
typedef struct _Bigint _Bigint;
typedef unsigned int INTERNAL_SIZE_T;
struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
void *_calloc_r(Reent *rptr, unsigned int n, unsigned int elem_size)
{
    mchunkptr p;
    INTERNAL_SIZE_T csz;
    INTERNAL_SIZE_T sz = n * elem_size;
    void *mem = _malloc_r(rptr, sz);
    if (mem == 0) {
        return 0;
    } else {
        p = ((mchunkptr)((char *)(mem)-2 * (sizeof(INTERNAL_SIZE_T))));
        csz = ((p)->size & ~(0x3));
        do {
            INTERNAL_SIZE_T mzsz = (csz - (sizeof(INTERNAL_SIZE_T)));
            if (mzsz <= 9 * sizeof(mzsz)) {
                INTERNAL_SIZE_T *mz = (INTERNAL_SIZE_T *)(mem);
                if (mzsz >= 5 * sizeof(mzsz)) {
                    *mz++ = 0;
                    *mz++ = 0;
                    if (mzsz >= 7 * sizeof(mzsz)) {
                        *mz++ = 0;
                        *mz++ = 0;
                        if (mzsz >= 9 * sizeof(mzsz)) {
                            *mz++ = 0;
                            *mz++ = 0;
                        }
                    }
                }
                *mz++ = 0;
                *mz++ = 0;
                *mz = 0;
            } else
                memset((mem), 0, mzsz);
        } while (0);
        return mem;
    }
}
