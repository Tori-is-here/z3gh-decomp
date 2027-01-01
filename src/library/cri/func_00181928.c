#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Range {
    s32 start;
    s32 size;
} Range;

typedef struct Methods {
    u8 pad_00[0x18];
    void (*unknown_18)(Stream *, s32, s32, Range *);
    void (*unknown_1C)(Stream *, s32, Range *);
    s32 (*unknown_20)(Stream *, s32, Range *);
} Methods;

typedef struct Object {
    u8 pad_000[0x388];
    Range unknown_388;
} Object;

s32 func_00181A18(Object *, s32, s32);
void func_001704D0(Range *, s32, Range *, Range *);
void func_00181D90(Stream *);

s32 func_00181928(Object *arg0, Stream *arg1)
{
    Range rest;
    s32 start;
    s32 bits;
    s32 result;

    arg1->methods->unknown_18(arg1, 1, 0x7FFFFFFF, &arg0->unknown_388);
    start = arg0->unknown_388.start & ~3;
    bits = (arg0->unknown_388.start - start) * 8;
    start += 8;
    result = func_00181A18(arg0, arg0->unknown_388.start, arg0->unknown_388.size);
    start += bits >> 3;
    start -= 4;
    func_001704D0(&arg0->unknown_388, start - arg0->unknown_388.start, &arg0->unknown_388, &rest);
    arg1->methods->unknown_20(arg1, 0, &arg0->unknown_388);
    arg1->methods->unknown_1C(arg1, 1, &rest);
    func_00181D90(arg1);
    return result;
}
