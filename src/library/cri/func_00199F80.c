#include "common.h"

enum E0 { E0_A = -1, E0_B };
enum E1 { E1_A = -1, E1_B };

typedef struct Object Object;
typedef struct State {
    s32 active;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    u8 unknown_10;
    u8 unknown_11;
    u8 unknown_12;
    u8 pad_13;
    s32 unknown_14;
    volatile s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    u8 pad_24[4];
    u8 decoder[0x48];
    volatile u8 ring[0x60];
    s32 unknown_D0;
    s32 unknown_D4;
} State;

typedef struct Setup {
    u8 pad_00[8];
    s32 width;
    volatile s32 height;
    enum E1 size;
} Setup;

typedef struct Area {
    s32 unknown_00;
    volatile Setup setup;
    u8 pad_18[0x10];
    u8 *work;
    u8 *volatile buffer;
    u8 pad_30[0xF98];
    volatile State state;
} Area;

struct Object {
    u8 pad_0000[0x1C70];
    Area *area;
};

extern s32 D_003DEB18;

s32 func_0019C5C0(void);
s32 func_00106F48(void *, void *, u32);
s32 func_0019A1A8(void);
s32 func_0019A2B0(void);
s32 func_0019A330(void);
s32 func_0019A358(void);
s32 func_00107D60(void *, s32, s32 (*)(void), Object *);
void func_0019A430(Object *);
s32 func_00199478(void *stub_0, void *stub_1, void *stub_2, s32, void *stub_4, s32);
s32 func_001997F0(void *stub_0);
s32 func_001999F0(void *stub_0);

#define ALIGN(p) ((u8 *)(((u32)(p) + 63) & ~63))

void func_00199F80(Object *arg0)
{
    Area *area = arg0->area;
    Setup *setup = &area->setup;
    State *state = &area->state;
    u8 *decoder = state->decoder;
    u8 *ring;
    u8 *out;
    void **last = &state->unknown_D0;
    s32 size;
    u8 *work;
    u8 *buffer;
    u8 *tags;
    u8 *extra;

    if (D_003DEB18 == 0) {
        state->active = 0;
        return;
    }
    size = setup->width * setup->height * 9 / 2 + 0x2800;
    if (area->work == 0) {
        area->work = ALIGN(setup->size);
        out = ALIGN(area->work + size);
        area->buffer = out;
    } else {
        area->work = ALIGN(area->work);
        out = ALIGN(area->buffer);
        area->buffer = out;
    }
    buffer = area->buffer;
    work = area->work;
    tags = ALIGN(buffer + 0x80000);
    extra = ALIGN(tags + 0x1010);
    if (func_0019C5C0() != 1) {
        func_00106F48(decoder, work, size);
        func_00107D60(decoder, 0, func_0019A1A8, arg0);
        func_00107D60(decoder, 1, func_0019A2B0, arg0);
        func_00107D60(decoder, 2, func_0019A330, arg0);
        func_00107D60(decoder, 3, func_0019A358, arg0);
    } else {
        func_0019A430(arg0);
    }
    ring = (u8 *)state + 0x70;
    func_00199478(ring, buffer, tags, 0x100, extra, 0x200);
    func_001997F0(ring);
    func_001999F0(ring);
    state->active = 1;
    state->unknown_10 = 0;
    state->unknown_11 = 0;
    state->unknown_12 = 0;
    last[1] = 0;
    state->unknown_04 = 0;
    state->unknown_08 = 0;
    state->unknown_0C = 0;
    state->unknown_14 = 0;
    state->unknown_18 = 0;
    state->unknown_1C = 0;
    state->unknown_20 = 0;
    last[0] = (void *)-1;
}
