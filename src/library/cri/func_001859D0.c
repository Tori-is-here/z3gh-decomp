#include "common.h"

typedef struct Entry {
    s32 used;
    s32 number;
    s32 a;
    s32 b;
    s32 c;
} Entry;

typedef struct Ring {
    s32 index;
    Entry entries[8];
} Ring;

typedef struct Object {
    u8 pad_00[0xB8];
    s32 count;
    s32 unknown_BC;
    Ring ring;
} Object;

void *func_001A1CE0(void *, u32);
s32 func_001A1EF8(void *, s32 *);
void func_001A1DA8(void *);
s32 func_00185B08(void *);
s32 func_00185740(void *);
s32 func_00185890(void *);

void func_001859D0(Object *arg0, void *arg1, u32 arg2)
{
    void *handle;
    s32 value;
    s32 a;
    s32 b;
    s32 c;
    Entry *entry;
    Ring *ring = &arg0->ring;
    s32 index;

    arg0->count++;
    if (arg2 < 2048)
        return;
    if (arg1 == 0)
        return;
    handle = func_001A1CE0(arg1, arg2);
    if (handle == 0)
        return;
    if (func_001A1EF8(handle, &value) == 0 || value == 0) {
        func_001A1DA8(handle);
        return;
    }
    a = func_00185B08(handle);
    b = func_00185740(handle);
    c = func_00185890(handle);
    index = arg0->ring.index;
    arg0->ring.entries[index].number = arg0->count - 1;
    arg0->ring.entries[index].a = a;
    arg0->ring.entries[index].b = b;
    arg0->ring.entries[index].c = c;
    arg0->ring.entries[index].used = 1;
    arg0->ring.index = (arg0->ring.index + 1) % 8;
    func_001A1DA8(handle);
}
