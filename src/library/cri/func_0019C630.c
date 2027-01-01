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

typedef struct Info {
    s32 words[8];
} Info;

s32 func_0019C830(Object *, Info *);
void func_00191070(void *);
void func_0018EB80(Object *);
s32 func_00194160(Object *, void *, s32);
s32 func_0019C410(Object *);
void func_0017C8F8(void *, const void *, u32);
Object *func_0019BF78(Config *, s32);
s32 func_00191D58(Object *, s32);
void func_001941E8(Object *, void *, s32);
s32 func_0019C8A0(Object *, s32, s32);
void func_0019C920(Object *);

s32 func_0019C630(Object *arg0)
{
    Config config;
    Info info;
    u8 tables[0x190];
    u8 names[0x40];
    Object *object;
    s32 count;
    s32 result;
    s32 position = 0;
    s32 active;

    config = arg0->config;
    do {
    } while (0);
    active = *(s32 *)&arg0->unknown_9A0[0x20];
    if (active != 0) {
        func_0019C830(arg0, &info);
        position = info.words[5];
    }
    func_00191070(arg0->unknown_78);
    func_0018EB80(arg0);
    count = func_00194160(arg0, names, 0x40);
    result = func_0019C410(arg0);
    if (result != 0)
        return result;
    func_0017C8F8(tables, arg0->unknown_B30, 0x190);
    object = func_0019BF78(&config, 0);
    if (object == NULL)
        return func_00191D58(NULL, 0xFF000202);
    func_0017C8F8(object->unknown_9A0, tables, 0x190);
    func_0017C8F8(object->unknown_B30, tables, 0x190);
    func_001941E8(object, names, count);
    if (active != 0) {
        result = func_0019C830(object, &info);
        if (result != 0)
            return result;
        result = func_0019C8A0(object, position, info.words[5]);
        if (result != 0)
            return result;
        func_0019C920(object);
    }
    return 0;
}
