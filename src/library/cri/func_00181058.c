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
    u8 unknown_00[0x1C];
    u32 hours;
    u32 minutes;
    u32 seconds;
    u32 pictures;
    u32 unknown_2C;
    s32 count;
} Header;

typedef struct Object {
    u8 unknown_000[0x1D0];
    Header header;
    u8 unknown_204[0xB0];
    u32 unknown_2B4;
    u32 unknown_2B8;
    u8 unknown_2BC[0xCC];
    Chunk chunk;
    u8 unknown_390[0x24];
    State state;
} Object;

void func_001704D0(Chunk *, s32, Chunk *, Chunk *);

s32 func_00181058(Object *arg0, Stream *arg1)
{
    Chunk rest;
    Chunk *chunk = &arg0->chunk;
    Header *header = &arg0->header;
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    u32 value;
    u8 *end;

    arg0->state = STATE_GROUP;
    header->count++;
    arg1->methods->get(arg1, 1, 0x7FFFFFFF, chunk);
    START_BITS_AFTER_CODE(chunk->data);
    GET_BITS(value, 25);
    header->unknown_2C = value & 0x3F;
    value >>= 6;
    header->pictures = value & 0x3F;
    value >>= 7;
    header->seconds = value & 0x3F;
    value >>= 6;
    header->minutes = value & 0x1F;
    header->hours = value >> 5;
    arg0->unknown_2B4 = window >> 31;
    if (bit == 31) {
        bit = 0;
        window = word;
        data += 4;
    } else {
        bit++;
        window <<= 1;
    }
    arg0->unknown_2B8 = window >> 31;
    if (bit == 31) {
        bit = 0;
        window = word;
        data += 4;
    } else {
        bit++;
        window <<= 1;
    }
    end = data + ((bit + 7) >> 3) - 8;
    func_001704D0(chunk, end - arg0->chunk.data, chunk, &rest);
    arg1->methods->put(arg1, 0, chunk);
    arg1->methods->unget(arg1, 1, &rest);
    return 0;
}
