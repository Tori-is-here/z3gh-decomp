#include "bit_reader.h"

typedef enum State { STATE_NONE, STATE_SEQUENCE, STATE_GROUP, STATE_PICTURE } State;
typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamMethods {
    u8 unknown_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
} StreamMethods;

struct Stream {
    StreamMethods *methods;
};

typedef struct Header {
    s32 width;
    s32 height;
    s32 columns;
    s32 rows;
    u32 rate;
    u8 unknown_14[0x20];
    s32 count;
    u8 unknown_38[0x10];
    u32 bit_rate;
    u32 buffer;
    u8 unknown_50[9];
    u8 aspect;
    u8 constrained;
} Header;

typedef struct Object {
    u8 unknown_000[0x1D0];
    Header header;
    u8 unknown_22C[0x78];
    u32 aspect;
    u32 bit_rate;
    u32 buffer;
    u32 constrained;
    u8 unknown_2B4[0x8C];
    s32 last;
    u8 unknown_344[0x44];
    Chunk chunk;
    u8 unknown_390[0x24];
    State state;
} Object;

void func_001704D0(Chunk *, s32, Chunk *, Chunk *);

s32 func_001809A0(Object *arg0, Stream *arg1)
{
    Chunk rest;
    Chunk *chunk = &arg0->chunk;
    Header *header = &arg0->header;
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    u32 flag;
    u32 value;
    u8 *end;
    s32 i;

    arg0->state = STATE_SEQUENCE;
    header->count++;
    arg1->methods->get(arg1, 1, 0x7FFFFFFF, chunk);
    START_BITS_AFTER_CODE(chunk->data);
    GET_BITS(header->width, 12);
    GET_BITS(header->height, 12);
    GET_BITS(arg0->aspect, 4);
    GET_BITS(value, 4);
    header->rate = value;
    GET_BITS(arg0->bit_rate, 18);
    SKIP_BITS(1);
    GET_BITS(arg0->buffer, 10);
    GET_BIT(arg0->constrained);
    GET_BIT(flag);
    if (flag != 0) {
        for (i = 0; i < 64; i++) {
            GET_BITS(value, 8);
        }
    }
    GET_BIT(flag);
    if (flag != 0) {
        for (i = 0; i < 64; i++) {
            GET_BITS(value, 8);
        }
    }
    header->columns = (header->width + 15) >> 4;
    header->rows = (header->height + 15) >> 4;
    arg0->last = header->rows * header->columns - 1;
    header->bit_rate = arg0->bit_rate;
    header->buffer = arg0->buffer;
    header->aspect = arg0->aspect;
    header->constrained = arg0->constrained;
    end = data + ((bit + 7) >> 3) - 8;
    func_001704D0(chunk, end - arg0->chunk.data, chunk, &rest);
    arg1->methods->put(arg1, 0, chunk);
    arg1->methods->unget(arg1, 1, &rest);
    return 0;
}
