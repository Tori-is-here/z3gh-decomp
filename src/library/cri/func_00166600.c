#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamMethods {
    u8 unknown_00[0x14];
    void (*reset)(Stream *);
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*available)(Stream *, s32);
} StreamMethods;

struct Stream {
    StreamMethods *methods;
};

extern const char D_0041A810[], D_0041A830[], D_0041A858[], D_0041A888[], D_0041A8B0[], D_0041A8D8[];

typedef struct SifDma {
    u32 source;
    u32 destination;
    s32 size;
    s32 mode;
} SifDma;

typedef struct Link {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    Stream *source;
    Stream *target;
    Chunk from;
    Chunk to;
    SifDma dma;
    s32 id;
    u8 unknown_30[8];
    s32 unknown_38;
    s32 unknown_3C;
} Link;

s32 format_deci2_debug_output(const char *, ...);
void func_0010AB58(void *, void *);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);
s32 sceSifSetDma(SifDma *, s32);

void func_00166600(Link *arg0)
{
    Chunk from;
    Chunk fromRest;
    Chunk to;
    Chunk toRest;
    s32 size;

    if (arg0->unknown_01 != 1)
        return;
    if (arg0->unknown_02 == 1) {
        arg0->source->methods->put(arg0->source, 0, &arg0->from);
        arg0->from.data = 0;
        arg0->from.size = 0;
        arg0->target->methods->put(arg0->target, 1, &arg0->to);
        arg0->to.data = 0;
        arg0->to.size = 0;
        arg0->unknown_02 = 0;
        arg0->unknown_3C += arg0->from.size;
        if (arg0->from.size != 0) {
            format_deci2_debug_output(D_0041A810);
            while (1) {
            }
        }
    }
    if (arg0->unknown_02 == 0) {
        arg0->source->methods->get(arg0->source, 1, 0x7FFFFFFF, &from);
        arg0->target->methods->get(arg0->target, 0, 0x7FFFFFFF, &to);
        size = from.size < to.size ? from.size : to.size;
        size = size / arg0->unknown_38 * arg0->unknown_38;
        func_001704D0(&from, size, &from, &fromRest);
        arg0->source->methods->unget(arg0->source, 1, &fromRest);
        func_001704D0(&to, size, &to, &toRest);
        arg0->target->methods->unget(arg0->target, 0, &toRest);
        if (size > 0) {
            if (from.size & 0x3F) {
                format_deci2_debug_output(D_0041A830);
                format_deci2_debug_output(D_0041A858, from.data, to.data, from.size);
                while (1) {
                }
            }
            if ((s32)from.data & 0x3F) {
                format_deci2_debug_output(D_0041A888);
                format_deci2_debug_output(D_0041A858, from.data, to.data, from.size);
                while (1) {
                }
            }
            if ((s32)to.data & 0x3F) {
                format_deci2_debug_output(D_0041A8B0);
                format_deci2_debug_output(D_0041A858, from.data, to.data, from.size);
                while (1) {
                }
            }
            func_0010AB58(from.data, from.data + from.size - 1);
            arg0->dma.source = (u32)from.data & 0xFFFFFFF;
            arg0->dma.destination = (u32)to.data;
            arg0->dma.size = from.size;
            arg0->dma.mode = 0;
            arg0->id = sceSifSetDma(&arg0->dma, 1);
            if (arg0->id == 0) {
                format_deci2_debug_output(D_0041A8D8);
                arg0->source->methods->unget(arg0->source, 1, &from);
                arg0->target->methods->unget(arg0->target, 0, &to);
            } else {
                arg0->from = from;
                arg0->to = to;
                arg0->unknown_02 = 1;
            }
        }
    }
}
