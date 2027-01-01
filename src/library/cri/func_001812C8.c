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
    u8 unknown_00[0x14];
    u32 unknown_14;
    u32 type;
} Header;

typedef struct Motion {
    u32 full;
    s32 size;
    s32 shift;
    s32 unit;
} Motion;

typedef struct Object {
    u8 unknown_000[0x1D0];
    Header header;
    u8 unknown_1EC[0xD0];
    u32 unknown_2BC;
    u8 unknown_2C0[0x14];
    s32 unknown_2D4;
    u8 unknown_2D8[4];
    s32 unknown_2DC;
    u8 unknown_2E0[12];
    Motion forward;
    u8 unknown_2FC[0x14];
    Motion backward;
    u8 unknown_320[0x68];
    Chunk chunk;
    u8 unknown_390[0x24];
    State state;
} Object;

void func_001704D0(Chunk *, s32, Chunk *, Chunk *);

s32 func_001812C8(Object *arg0, Stream *arg1)
{
    Chunk rest;
    Chunk *chunk = &arg0->chunk;
    Header *header = &arg0->header;
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    u32 value;
    s32 size;
    u8 *end;
    u8 *last;
    u32 type;

    arg0->state = STATE_PICTURE;
    arg1->methods->get(arg1, 1, 0x7FFFFFFF, chunk);
    START_BITS_AFTER_CODE(chunk->data);
    GET_BITS(header->unknown_14, 10);
    GET_BITS(value, 3);
    header->type = value;
    GET_BITS(arg0->unknown_2BC, 16);
    type = header->type;
    if (type == 2 || type == 3) {
        Motion *motion = &arg0->forward;
        GET_BIT(motion->full);
        GET_BITS(value, 3);
        value--;
        motion->size = value;
        motion->shift = 27 - value;
        motion->unit = 1 << value;
    }
    if (type == 3) {
        Motion *motion = &arg0->backward;
        GET_BIT(motion->full);
        GET_BITS(value, 3);
        value--;
        motion->size = value;
        motion->shift = 27 - value;
        motion->unit = 1 << value;
    }
    arg0->unknown_2D4 = arg0->unknown_2DC;
    while (1) {
        if ((s32)window >= 0) {
            SKIP_BITS(1);
            break;
        }
        SKIP_BITS(9);
        last = data + ((bit + 7) >> 3);
        last -= 8;
        if (last - arg0->chunk.data >= arg0->chunk.size)
            return -3;
    }
    end = data + ((bit + 7) >> 3) - 8;
    func_001704D0(chunk, end - arg0->chunk.data, chunk, &rest);
    arg1->methods->put(arg1, 0, chunk);
    arg1->methods->unget(arg1, 1, &rest);
    return 0;
}
