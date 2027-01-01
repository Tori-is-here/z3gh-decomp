#include "common.h"

typedef struct Shared {
    u8 pad_00[0x3C];
    s32 count;
} Shared;

typedef struct Dma {
    u32 from;
    u32 to;
    s32 size;
    s32 mode;
} Dma;

typedef struct Link {
    s8 type;
    s8 busy;
    s8 unknown_02;
    s8 unknown_03;
    s32 unknown_04;
    s32 count;
    u8 *buffer;
    s32 size;
    Shared *shared;
    u32 to;
    s32 length;
    void (*read)(s32, u8 *, s32);
    s32 read_arg;
    void (*write)(s32, u8 *, s32);
    s32 write_arg;
    Dma dma;
    s32 id;
} Link;

void func_0010AB58(void *, void *);
void func_0010AC98(void *, void *);
s32 sceSifSetDma(Dma *, s32);

extern s32 D_003C862C;
extern s32 D_003C8638;

void func_00167170(Link *arg0)
{
    D_003C8638++;

    if (arg0->busy == 1 && arg0->shared->count > arg0->count) {
        func_0010AC98(arg0->buffer, arg0->buffer + arg0->size - 1);
        arg0->read(arg0->read_arg, arg0->buffer, arg0->size);
        arg0->count = arg0->shared->count;
        arg0->busy = 0;
    }
    {
        Link *link = arg0;
        if ((*(s32 *)link & 0xFFFF00) == 0x10000 && D_003C862C == 1) {
            link->write(link->write_arg, link->buffer, link->size);
            {
                link->count++;
                link->shared->count = link->count;
                func_0010AB58(link->buffer, link->buffer + link->size - 1);
                func_0010AC98(link->buffer, link->buffer + 63 + link->size);
                link->dma.from = (u32)link->buffer & 0x0FFFFFFF;
                link->dma.to = link->to;
            }
            link->dma.size = link->length;
            link->dma.mode = 0;
            link->id = sceSifSetDma(&link->dma, 1);
            link->busy = 1;
        }
    }
}
