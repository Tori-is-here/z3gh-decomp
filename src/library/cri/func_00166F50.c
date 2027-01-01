#include "common.h"

typedef struct Stream {
    s8 used;
    s8 unknown_01;
    s8 unknown_02;
    void *handle;
    s32 unknown_08;
    u8 *buffer;
    s32 size;
    u8 *extra;
    s32 argument;
    s32 total;
    void *first;
    s32 unknown_24;
    void *second;
    s32 unknown_2C;
    s32 unknown_30[5];
} Stream;

extern Stream D_003C8640[16];
extern const char D_0041A988[];
extern const char D_0041A9A8[];
extern const char D_0041A9C8[];
extern const char D_0041A9E0[];
extern const char D_0041A9F8[];

void func_0010CF48(const char *, ...);
void *func_00166DC0(u32, u8 *, s32, s32);
void *memset(void *, s32, u32);
void func_0010AB58(void *, void *);
void func_0010AC98(void *, void *);
void func_00166E80(void);
void func_00166E98(void);

Stream *func_00166F50(u32 arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    Stream *stream;

    if ((u32)arg1 & 63) {
        func_0010CF48(D_0041A988);
        return 0;
    }
    if (arg2 & 31) {
        func_0010CF48(D_0041A9A8);
        return 0;
    }
    if (arg3 & 63) {
        func_0010CF48(D_0041A9C8, arg3);
        return 0;
    }
    if (arg0 >= 16) {
        func_0010CF48(D_0041A9E0, arg0);
        return 0;
    }
    stream = &D_003C8640[arg0];
    if (stream->used)
        return 0;
    stream->handle = func_00166DC0(arg0, arg1, arg2, arg3);
    if (stream->handle == 0) {
        func_0010CF48(D_0041A9F8);
        return 0;
    }
    stream->size = arg3 - 64;
    stream->total = arg3;
    stream->argument = arg2;
    stream->extra = (u8 *)((u32)(arg1 + stream->size) | 0x20000000);
    stream->unknown_08 = 0;
    stream->buffer = arg1;
    stream->unknown_01 = 0;
    memset(arg1, 0, arg3 - 64);
    func_0010AB58(stream->buffer, stream->buffer + stream->size + 63);
    func_0010AC98(stream->buffer, stream->buffer + stream->size + 63);
    stream->first = func_00166E80;
    stream->unknown_24 = 0;
    stream->second = func_00166E98;
    stream->unknown_2C = 0;
    stream->unknown_02 = 1;
    stream->used = 1;
    return stream;
}
