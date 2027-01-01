#include "common.h"

typedef struct Config {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08[13];
    u8 *work;
    s32 size;
} Config;

typedef struct Object {
    Config config;
    s32 unknown_44;
    s32 unknown_48;
    s32 unknown_4C;
    s32 unknown_50;
    s32 unknown_54;
    u8 pad_58[0x20];
    u8 unknown_78[0x894];
    u8 unknown_90C[0x40];
    u8 unknown_94C[0x40];
    u8 unknown_98C[0x14];
    u8 unknown_9A0[0x190];
    u8 unknown_B30[0x190];
    u8 unknown_CC0[0x5C0];
    u8 unknown_1280[0x960];
    u8 unknown_1BE0[0x1608];
    u8 unknown_31E8[0x10];
    u8 unknown_31F8[0x10];
} Object;

extern u8 D_003DE8E0[];

void func_0017CD68(void *, s32, u32);
void func_00191058(void *);
void func_0019C168(void *);
void func_0019C1D0(void *);
void func_0019C228(void *);
void func_00191D40(void *);
void func_0017C8F8(void *, const void *, u32);
void func_0019E510(Object *, void *);
s32 func_0018E8C0(Object *, void *, Config *);
void func_001A01E0(Object *, void *, Config *, s32);
void func_0019CFD8(void *);
s32 func_0019C358(Object *);

Object *func_0019BF78(Config *arg0, s32 arg1)
{
    Object *object;
    u8 *work = arg0->work;

    func_0017CD68(work, 0, (u32)arg0->size >> 2);
    arg0->unknown_04 = (arg0->unknown_04 + 31) & ~31;
    object = (Object *)(((u32)work + 31) & ~31);
    object->unknown_4C = 0;
    object->unknown_48 = 0;
    object->config = *arg0;
    object->unknown_50 = 0;
    object->unknown_44 = 1;
    object->unknown_54 = 0;
    func_00191058(object->unknown_78);
    func_0019C168(object->unknown_90C);
    func_0019C1D0(object->unknown_94C);
    func_0019C228(object->unknown_31F8);
    func_00191D40(object->unknown_98C);
    func_0017C8F8(object->unknown_9A0, D_003DE8E0, 0x190);
    func_0017C8F8(object->unknown_B30, D_003DE8E0, 0x190);
    func_0019E510(object, object->unknown_CC0);
    if (func_0018E8C0(object, object->unknown_1280, arg0) != 0)
        return NULL;
    func_001A01E0(object, object->unknown_1BE0, arg0, arg1);
    func_0019CFD8(object->unknown_31E8);
    if (func_0019C358(object) != 0)
        return NULL;
    object->unknown_4C = 1;
    object->unknown_48 = 1;
    return object;
}
