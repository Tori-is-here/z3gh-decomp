#include "common.h"

typedef struct Inner {
    s32 unknown_00;
    u8 pad_04[0x8C];
    s32 size;
    u8 data[0x800];
} Inner;

typedef struct Object {
    u8 pad_00[0x78];
    Inner inner;
} Object;

typedef void (*Hook)(s32, void *, s32);

s32 func_0019E0E8(Object *, s32);
void func_0017C8F8(void *, const void *, s32);
void func_00191478(Inner *);
void func_00191A98(Object *);
void func_001912B0(Object *);

static inline s32 is_busy(Inner *inner) { return inner->unknown_00 != 0; }

static inline void put(Inner *inner, void *data, s32 length)
{
    s32 size = length < 0x801 ? length : 0x800;

    func_0017C8F8(inner->data, data, size);
    inner->size = size;
}

s32 func_001911E8(Object *arg0, void *arg1, s32 arg2)
{
    Hook hook;
    s32 argument;
    hook = (Hook)func_0019E0E8(arg0, 75);
    argument = func_0019E0E8(arg0, 76);
    if (hook != 0)
        hook(argument, arg1, arg2);
    if (is_busy(&arg0->inner))
        return 0;
    put(&arg0->inner, arg1, arg2);
    func_00191478(&arg0->inner);
    func_00191A98(arg0);
    func_001912B0(arg0);
    return 1;
}
