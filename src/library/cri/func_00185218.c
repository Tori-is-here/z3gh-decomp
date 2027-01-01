#include "common.h"

typedef struct Block {
    u8 *data;
    s32 size;
} Block;

typedef struct Packet {
    u8 pad_00[0x38];
    Block *unknown_38;
} Packet;

typedef struct Object {
    u8 pad_00[0x180];
    u8 *unknown_180;
    s32 unknown_184;
    u8 *unknown_188;
    s32 unknown_18C;
} Object;

s32 func_00185FB0(Object *);
void func_001A6080(u8 *, s32, u8 **, s32 *);
void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
void func_0018A0B8(Object *, u8 *, s32);

void func_00185218(Object *arg0, Packet *arg1)
{
    u8 *start;
    s32 length;
    u8 *data = arg1->unknown_38->data;
    s32 size = arg1->unknown_38->size;

    if (func_00185FB0(arg0) == 1 && arg0->unknown_180 != NULL) {
        if (data != NULL && size > 4) {
            func_001A6080(data + 4, size - 4, &start, &length);
        } else {
            start = NULL;
            length = 0;
        }
        if (start != NULL && length > 0) {
            if (arg0->unknown_184 < length)
                length = arg0->unknown_184;
            memset(arg0->unknown_180, 0, arg0->unknown_184);
            memcpy(arg0->unknown_180, start, length);
            arg0->unknown_188 = arg0->unknown_180;
            arg0->unknown_18C = length;
        } else {
            arg0->unknown_188 = NULL;
            arg0->unknown_18C = 0;
        }
        func_0018A0B8(arg0, arg0->unknown_188, arg0->unknown_18C);
    }
}
