#include "common.h"

typedef struct Reent {
    u8 pad_00[0x38];
    s32 initialized;
} Reent;

typedef struct Buffer {
    u8 *base;
    s32 size;
} Buffer;

typedef struct File {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    Buffer bf;
    s32 lbfsize;
    void *cookie;
    s32 (*read)(void *, char *, s32);
    s32 (*write)(void *, char *, s32);
    u8 pad_28[8];
    Buffer ub;
    u8 pad_38[0x1C];
    Reent *data;
} File;

extern Reent *D_003A6648;

void __sinit(Reent *);
s32 _fwalk(Reent *, s32 (*)(File *));

s32 fflush(File *arg0)
{
    u8 *p;
    s32 n;
    s32 t;

    if (arg0 == NULL)
        return _fwalk(D_003A6648, fflush);
    do {
        if (arg0->data == NULL)
            arg0->data = D_003A6648;
        if (!arg0->data->initialized)
            __sinit(arg0->data);
    } while (0);
    t = arg0->flags;
    if ((t & 8) == 0 || (p = arg0->bf.base) == NULL)
        return 0;
    n = arg0->p - p;
    arg0->p = p;
    arg0->w = t & 3 ? 0 : arg0->bf.size;
    while (n > 0) {
        t = arg0->write(arg0->cookie, (char *)p, n);
        if (t <= 0) {
            arg0->flags |= 0x40;
            return -1;
        }
        n -= t;
        p += t;
    }
    return 0;
}
