#include "common.h"

typedef struct Chunk {
    s32 first;
    s32 second;
    s32 third;
    s32 rest[5];
} Chunk;

void func_001764F8(Chunk *, Chunk *);

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    u8 pad_08[0x3C];
    s32 unknown_44;
    s32 unknown_48;
} Object;

void func_001A3320(s32 arg0, Object *arg1, s32 arg2)
{
    Chunk first;
    Chunk second;

    first.second = arg1->unknown_44;
    second.second = arg1->unknown_44;
    second.first = arg2;
    first.first = arg1->unknown_04;
    first.third = arg1->unknown_48;
    second.third = arg1->unknown_48;
    func_001764F8(&first, &second);
}
