/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_00123B90.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* __sinit: from https://github.com/new-coke/rez-decomp (src/libc/stdio/findfp.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef struct __sFILE_a {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct {
        unsigned char *_base;
        int _size;
    } _bf;
    int _lbfsize;
    void *_cookie;
    void *_read;
    void *_write;
    void *_seek;
    void *_close;
    struct {
        unsigned char *_base;
        int _size;
    } _ub;
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[3];
    unsigned char _nbuf[1];
    struct {
        unsigned char *_base;
        int _size;
    } _lb;
    int _blksize;
    int _offset;
    struct _reent_a *_data;
} FILE_a;
struct _glue_a {
    struct _glue_a *_next;
    int _niobs;
    FILE_a *_iobs;
};
struct _reent_sinit_a {
    int _errno;
    char pad_04[52];
    int __sdidinit;
    void (*__cleanup)(struct _reent_a *);
    char pad_40[408];
    struct _glue_a __sglue;
    FILE_a __sf[3];
};
struct _reent_a {
    int _errno;
    void *_stdin;
    void *_stdout;
    void *_stderr;
};
void func_00123900(FILE_a *ptr, int flags, int file, struct _reent_a *data);
void _cleanup_r(struct _reent_a *ptr);
int _write(int fd, const void *buf, int n);
int _read(int fd, void *buf, int n);
int _close(void);
void __sinit(struct _reent_a *ptr)
{
    struct _reent_sinit_a *s = (struct _reent_sinit_a *)ptr;
    s->__cleanup = _cleanup_r;
    s->__sdidinit = 1;
    func_00123900(&s->__sf[0], 4, 0, ptr);
    func_00123900(&s->__sf[1], 9, 1, ptr);
    func_00123900(&s->__sf[2], 10, 2, ptr);
    s->__sglue._next = ((void *)0);
    s->__sglue._niobs = 3;
    s->__sglue._iobs = &s->__sf[0];
}
