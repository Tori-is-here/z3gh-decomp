#include "common.h"

typedef struct Chunk {
    s8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct Methods {
    u8 unknown_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*count)(Stream *, s32);
} Methods;

struct Stream {
    Methods *methods;
};

typedef struct Object {
    s8 unknown_00;
    s8 state;
    s8 unknown_02;
    s8 is_ended;
    void *decoder;
    Stream *input;
    Stream *output;
    s32 unknown_10;
    Chunk chunk;
    u8 unknown_1C[0x18];
    s32 unknown_34;
    s32 unknown_38;
    s32 limit;
    s32 position;
    s32 unknown_44;
    void (*callback)(void *);
    void *argument;
    u8 unknown_50[0x4C];
    s32 unknown_9C;
} Object;

s32 func_001521D8(void *);
void func_00152540(void *, s8 *, s32);
void func_001525C8(void *);
s32 func_001543F0(s8 *, s32, s16 *);
s32 func_0015B278(Object *);
s32 func_0015B2A8(Object *);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);

void func_0015A6F8(Object *arg0)
{
    Chunk rest;
    s16 size;
    void *decoder = arg0->decoder;
    Stream *input = arg0->input;
    s32 needed;
    s32 i;
    s32 is_found;
    s32 n;

    if (arg0->limit >= 0 && arg0->position >= arg0->limit && arg0->callback != 0)
        arg0->callback(arg0->argument);
    if (arg0->is_ended == 1 && input->methods->count(input, 1) == 0) {
        arg0->state = 3;
        return;
    }
    input->methods->get(input, 1, 0x7FFFFFFF, &arg0->chunk);
    if (func_001521D8(decoder) == 0 && arg0->chunk.size >= 4 &&
        (u16)(((u8 *)arg0->chunk.data)[1] | (*(u16 *)arg0->chunk.data << 8)) == 0x8001) {
        arg0->state = 3;
        if (func_001543F0(arg0->chunk.data, arg0->chunk.size, &size) == 0) {
            if (arg0->chunk.size < size) {
                input->methods->unget(input, 1, &arg0->chunk);
                return;
            }
            func_001704D0(&arg0->chunk, size, &arg0->chunk, &rest);
            input->methods->put(input, 0, &arg0->chunk);
            input->methods->unget(input, 1, &rest);
        }
        if (arg0->unknown_9C != 0) {
            for (;;) {
                input->methods->get(input, 1, 0x7FFFFFFF, &arg0->chunk);
                if (arg0->chunk.size == 0)
                    break;
                n = arg0->chunk.size;
                i = 0;
                is_found = i < n;
                if (is_found && arg0->chunk.data[i] == 0) {
                    do {
                        i++;
                    } while (i < arg0->chunk.size && arg0->chunk.data[i] == 0);
                    is_found = i < n;
                }
                func_001704D0(&arg0->chunk, i, &arg0->chunk, &rest);
                input->methods->put(input, 0, &arg0->chunk);
                input->methods->unget(input, 1, &rest);
                if (is_found)
                    break;
            }
        }
        return;
    }
    if (arg0->unknown_34 >= func_0015B2A8(arg0)) {
        arg0->state = 3;
        input->methods->unget(input, 1, &arg0->chunk);
        return;
    }
    needed = func_0015B278(arg0);
    if (arg0->output->methods->count(arg0->output, 0) / 2 < needed) {
        input->methods->unget(input, 1, &arg0->chunk);
        return;
    }
    if (func_001521D8(decoder) == 10)
        input->methods->unget(input, 1, &arg0->chunk);
    if (func_001521D8(decoder) == 15)
        input->methods->unget(input, 1, &arg0->chunk);
    func_00152540(decoder, arg0->chunk.data, arg0->chunk.size);
    func_001525C8(decoder);
}
