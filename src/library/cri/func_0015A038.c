#include "common.h"

typedef struct Object {
    s8 used;
    s8 unknown_01;
    s8 channels;
    u8 pad_03;
    void *player;
    s32 unknown_08;
    s32 streams[15];
    s32 unknown_48;
    s32 unknown_4C;
    s32 unknown_50;
    s32 unknown_54;
    u8 pad_58[0x50];
} Object;

extern Object D_003C3DF0[];

s32 func_0016FCA8(s32);
s32 func_0016FCB0(s32);
s32 func_0016FCB8(s32);
void *func_00151B28(s32, s32, s32, s32);
void adxsjd_get_wr(void);
void func_001521B0(void *, void (*)(void), Object *);
void func_00159FF8(Object *);

Object *func_0015A038(s32 arg0, s32 arg1, s32 *arg2)
{
    s32 i;
    Object *object;
    s32 stream = arg2[0];
    s32 buffer;
    s32 size;
    s32 extra;

    for (i = 0; i < 16; i++) {
        if (D_003C3DF0[i].used == 0)
            break;
    }
    if (i == 16)
        return NULL;
    object = &D_003C3DF0[i];
    buffer = func_0016FCA8(stream);
    size = func_0016FCB0(stream) / 2;
    extra = func_0016FCB8(stream) / 2;
    object->player = func_00151B28(arg1, buffer, size, size + extra);
    if (object->player == NULL)
        return NULL;
    func_001521B0(object->player, adxsjd_get_wr, object);
    object->unknown_08 = arg0;
    object->channels = arg1;
    {
        s32 j;
        for (j = 0; j < arg1; j++)
            object->streams[j] = arg2[j];
    }
    object->unknown_01 = 0;
    func_00159FF8(object);
    object->unknown_48 = 0;
    object->unknown_4C = 0;
    object->unknown_50 = 0;
    object->unknown_54 = 0;
    object->used = 1;
    return object;
}
