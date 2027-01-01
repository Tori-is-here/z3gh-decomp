#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 state;
    u8 pad_03[5];
    u64 size;
    s32 total;
    s32 unknown_14;
    s32 unknown_18;
    s32 position;
    void *buffer;
    s32 count;
    s32 done;
    void *handle;
} Object;

void func_00169110(void *, const char *);
s32 func_00169140(void);
void *func_001652E0(void);
void func_001691F8(Object *);
s32 func_001654F8(void *, s32, s32, u64, void *);
void func_00165E40(void);
void func_00165D30(void);
void func_00165368(void *);

extern s32 D_003CA510;
extern const char D_0041B110[];
extern const char D_0041B128[];
extern const char D_0041B148[];

s32 func_00169A58(Object *arg0, s32 arg1, void *arg2)
{
    s32 available;
    u64 bytes;

    if (arg0 == 0) {
        func_00169110(arg0, D_0041B110);
        return 0;
    }
    if (arg1 < 0) {
        func_00169110(arg0, D_0041B128);
        return 0;
    }
    if (arg2 == 0) {
        func_00169110(arg0, D_0041B148);
        return 0;
    }
    if (func_00169140() == 1)
        return 0;
    if (arg0->state == 2)
        return 0;
    if (arg1 == 0) {
        arg0->state = 1;
        return 0;
    }
    arg0->handle = func_001652E0();
    if (arg0->handle == 0)
        return 0;
    available = arg0->total - arg0->position;
    arg0->buffer = arg2;
    arg0->count = arg1 < available ? arg1 : available;
    bytes = arg1 * 2048;
    bytes = arg0->size < bytes ? arg0->size : bytes;
    func_001691F8(arg0);
    if (func_001654F8(arg0->handle, arg0->unknown_18, arg0->position, bytes, arg2) == 0)
        return 0;
    if (D_003CA510 == 1) {
        func_00165E40();
        func_00165D30();
        arg0->position += arg0->count;
        func_00165368(arg0->handle);
        arg0->handle = 0;
        arg0->state = 1;
        arg0->done = arg0->count;
    } else {
        arg0->state = 2;
        arg0->done = 0;
    }
    arg0->unknown_14 = 0;
    return arg0->count;
}
