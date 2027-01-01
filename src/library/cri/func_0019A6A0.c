#include "common.h"

typedef struct Size {
    s32 width;
    s32 height;
} Size;

typedef struct Queue {
    s32 unknown_00;
    s32 unknown_04;
    s32 width;
    s32 height;
} Queue;

typedef struct Ipu {
    u8 pad_00[0x14];
    s32 busy;
    s32 stopped;
    u8 pad_1C[0xC];
    u8 first[0x48];
    u8 second[4];
} Ipu;

typedef struct Decoder {
    s32 unknown_00;
    Queue queue;
    u8 pad_14[0xFB4];
    Ipu ipu;
} Decoder;

typedef struct Object {
    u8 pad_0000[0x38];
    s32 mode;
    u8 pad_003C[0x1C34];
    Decoder *decoder;
} Object;

typedef struct Target {
    u8 pad_00[0x20];
    s32 address;
} Target;

s32 func_00199EC0(Object *);
s32 func_00180220(void);
s32 func_00180228(s32, s32, Target *);
void func_00199AF0(void *);
void func_001997F0(void *);
void func_00107BE8(void *, s32, s32);
void func_00107C30(void *, s32, s32);
void func_001999F0(void *);
void func_0019A990(Object *);

s32 func_0019A6A0(s32 arg0, s32 arg1, Target *arg2, Object *arg3)
{
    Decoder *decoder;
    Queue *queue;
    Ipu *ipu;
    s32 result;
    s32 blocks;
    s32 mode;

    if (func_00199EC0(arg3) == 0)
        return func_00180220();
    decoder = arg3->decoder;
    queue = &decoder->queue;
    ipu = &decoder->ipu;
    result = func_00180228(arg0, arg1, arg2);
    func_00199AF0(decoder->ipu.second);
    func_001997F0(decoder->ipu.second);
    mode = arg3->mode;
    ipu->busy = 1;
    blocks = (queue->width / 16) * (queue->height / 16);
    if (mode == 2) {
        func_00107BE8(decoder->ipu.first, arg2->address, blocks);
    } else {
        func_00107C30(decoder->ipu.first, arg2->address, blocks);
    }
    ipu->busy = 0;
    func_001999F0(ipu->second);
    func_0019A990(arg3);
    if (ipu->stopped != 0)
        return -3;
    return result;
}
