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

typedef struct Reader {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    Stream *stream;
    s32 file;
    s32 unknown_0C;
    u8 unknown_10[4];
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    Chunk chunk;
    s32 unknown_2C;
    s32 unknown_30;
    u32 unknown_34;
    void (*unknown_38)(s32);
    s32 unknown_3C;
    s32 unknown_40;
    s8 unknown_44;
    u8 unknown_45[3];
    s8 unknown_48;
    u8 unknown_49[15];
    s32 unknown_58;
    u32 unknown_5C;
} Reader;

extern s32 D_003C6A1C;

void func_0015E330(void);
void func_00163D00(s32, s32, s32);
s32 func_00163D68(s32, s32, u8 *);
s32 func_00163EF0(s32);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);
void func_001713C0(void);
void func_001713D8(void);

void func_0015E348(Reader *arg0)
{
    Chunk first;
    Chunk rest;
    Stream *stream = arg0->stream;
    s32 status = func_00163EF0(arg0->file);

    func_001713C0();
    if (arg0->unknown_02 == 1) {
        if (status == 1) {
            s32 size;
            s32 end;
            arg0->unknown_02 = 0;
            func_001713D8();
            size = arg0->unknown_20 << 11;
            func_001704D0(&arg0->chunk, size, &first, &rest);
            stream->methods->put(stream, 1, &first);
            stream->methods->unget(stream, 0, &rest);
            {
                s32 done = arg0->unknown_58 + arg0->unknown_20;
                s32 blocks = arg0->unknown_30;
                arg0->unknown_34 += size;
                arg0->chunk.data = 0;
                arg0->unknown_58 = done;
                arg0->chunk.size = 0;
                end = arg0->unknown_14;
                if (done == blocks) {
                    if (arg0->unknown_38 != 0) {
                        arg0->unknown_38(arg0->unknown_3C);
                    }
                }
                if (arg0->unknown_58 >= end ||
                    ((arg0->unknown_34 >> 11) >= arg0->unknown_5C && arg0->unknown_5C <= 0xFFFFE)) {
                    arg0->unknown_01 = 3;
                }
            }
            arg0->unknown_03 = 0;
        } else if (status == 3) {
            arg0->unknown_02 = 0;
            func_001713D8();
            stream->methods->unget(stream, 0, &arg0->chunk);
            arg0->chunk.data = 0;
            arg0->chunk.size = 0;
            if (D_003C6A1C >= 0) {
                if (arg0->unknown_03 >= D_003C6A1C) {
                    arg0->unknown_01 = 4;
                } else {
                    arg0->unknown_03++;
                }
            }
        } else {
            func_001713D8();
        }
        return;
    }
    arg0->unknown_02 = 1;
    arg0->chunk.data = 0;
    arg0->chunk.size = 0;
    func_001713D8();
    if (arg0->unknown_44 == 1) {
        arg0->unknown_02 = 0;
        return;
    }
    if (arg0->unknown_48 == 1) {
        arg0->unknown_02 = 0;
        return;
    }
    if (arg0->unknown_14 == 0) {
        arg0->unknown_02 = 0;
        arg0->unknown_20 = 0;
        arg0->unknown_01 = 3;
        return;
    }
    if (stream == 0 || stream->methods == 0) {
        arg0->unknown_02 = 0;
        func_0015E330();
        return;
    }
    if (arg0->unknown_40 - stream->methods->available(stream, 0) >= arg0->unknown_1C) {
        arg0->unknown_02 = 0;
        return;
    }
    stream->methods->get(stream, 0, arg0->unknown_18, &rest);
    {
        s32 count = rest.size / 2048;
        s32 limit = arg0->unknown_30 - arg0->unknown_58;
        s32 left = arg0->unknown_14 - arg0->unknown_58;
        count = (count < limit) ? count : limit;
        count = (count < left) ? count : left;
        count = (count < arg0->unknown_2C) ? count : arg0->unknown_2C;
        func_00163D00(arg0->file, arg0->unknown_0C + arg0->unknown_58, 0);
        arg0->unknown_20 = func_00163D68(arg0->file, count, rest.data);
        arg0->chunk.data = rest.data;
        arg0->chunk.size = rest.size;
    }
    if (arg0->unknown_20 <= 0) {
        stream->methods->unget(stream, 0, &arg0->chunk);
        arg0->chunk.data = 0;
        arg0->chunk.size = 0;
        arg0->unknown_02 = 0;
        if (func_00163EF0(arg0->file) == 3) {
            if (D_003C6A1C >= 0) {
                if (arg0->unknown_03 >= D_003C6A1C) {
                    arg0->unknown_01 = 4;
                } else {
                    arg0->unknown_03++;
                }
            }
        }
    }
}
