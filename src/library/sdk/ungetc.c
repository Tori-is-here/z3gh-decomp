/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/ico_ungetc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libc/stdio/ungetc.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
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
extern Reent *D_003A6648;
typedef struct _Bigint _Bigint;
void __sinit(Reent *s);
int __submore(Fil *fp);
struct Fil;
int fflush(struct Fil *fp);
int ungetc(int c, Fil *fp)
{
    if (c == -1)
        return -1;

    do {
        if (fp->data == 0)
            fp->data = D_003A6648;
        if (fp->data->sdidinit == 0)
            __sinit(fp->data);
    } while (0);
    fp->flags &= ~0x20;
    if ((fp->flags & 4) == 0) {
        if ((fp->flags & 0x10) == 0)
            return -1;
        if (fp->flags & 8) {
            if (fflush(fp))
                return -1;
            fp->flags &= ~8;
            fp->w = 0;
            fp->lbfsize = 0;
        }
        fp->flags |= 4;
    }
    c = (unsigned char)c;
    if (fp->ub.base != 0) {
        if (fp->r >= fp->ub.size && __submore(fp))
            return -1;
        *--fp->p = c;
        fp->r += 1;
        return c;
    }
    if (fp->bf.base != 0 && fp->p > fp->bf.base && fp->p[-1] == c) {
        fp->p -= 1;
        fp->r += 1;
        return c;
    }
    fp->ur = fp->r;
    fp->up = fp->p;
    fp->ub.base = fp->ubuf;
    fp->ub.size = 3;
    fp->ubuf[2] = c;
    fp->p = &fp->ubuf[2];
    fp->r = 1;
    return c;
}
