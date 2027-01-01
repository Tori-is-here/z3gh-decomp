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
    u8 pad_1C[0x14];
    Buffer ub;
    u8 pad_38[8];
    u8 ubuf[3];
    u8 nbuf[1];
    u8 pad_44[0x10];
    Reent *data;
} File;

extern Reent *D_003A6648;

void __sinit(Reent *);
void _free_r(Reent *, void *);
void __smakebuf(File *);

s32 func_0012CBA0(File *arg0)
{
    do {
        if (arg0->data == NULL)
            arg0->data = D_003A6648;
        if (!arg0->data->initialized)
            __sinit(arg0->data);
    } while (0);
    if ((arg0->flags & 8) == 0) {
        if ((arg0->flags & 0x10) == 0)
            return -1;
        if (arg0->flags & 4) {
            if (arg0->ub.base != NULL) {
                if (arg0->ub.base != arg0->ubuf)
                    _free_r(arg0->data, arg0->ub.base);
                arg0->ub.base = NULL;
            }
            arg0->flags &= ~0x24;
            arg0->r = 0;
            arg0->p = arg0->bf.base;
        }
        arg0->flags |= 8;
    }
    if (arg0->bf.base == NULL)
        __smakebuf(arg0);
    if (arg0->flags & 1) {
        arg0->w = 0;
        arg0->lbfsize = -arg0->bf.size;
    } else {
        arg0->w = arg0->flags & 2 ? 0 : arg0->bf.size;
    }
    return 0;
}
