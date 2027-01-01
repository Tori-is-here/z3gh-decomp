/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/ico_sscanf.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libc/stdio/sscanf.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

unsigned int strlen_001284F0(const char *s);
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
int __svfscanf(Fil *fp, const char *fmt0, char *ap);
struct Fil;
int eofread(void *cookie, char *buf, int len);
int sscanf(const char *str, const char *fmt, ...)
{
    Fil f;
    char *va;
    f.flags = 4;
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.r = strlen_001284F0(str);
    f.read = eofread;
    f.ub.base = 0;
    f.lb.base = 0;
    f.data = D_003A6648;
    va = (char *)__builtin_next_arg(fmt) - 48;
    return __svfscanf(&f, fmt, va);
}
