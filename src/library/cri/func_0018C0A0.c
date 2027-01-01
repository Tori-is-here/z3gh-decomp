#include "common.h"

typedef struct Entry {
    u8 pad_00[0x2B8];
} Entry;
typedef struct Object {
    u8 pad_00[0x50];
    void (*unknown_50)(s32);
    s32 unknown_54;
    u8 pad_58[0x14];
    Entry entries[8];
} Object;
extern s32 D_003DD264;
Object *func_00185CF8(void);
s32 func_0018B728(u8 *);
void func_0018C008(void);
void func_0018C198(Entry *);
void func_0018C330(s32);
s32 func_0019AE58(void);
void func_0018C038(void);
s32 func_0018C428(void);
void func_0018C0A0(void)
{
    Object *object = func_00185CF8();
    void (*hook)(s32) = object->unknown_50;
    s32 argument = object->unknown_54;
    if (hook != 0)
        hook(argument);
}
s32 func_0018C0D0(void)
{
    Object *object;
    s32 i;
    s32 result;
    Entry *entry;
    s32 one;
    if (D_003DD264 != 1)
        return 0;
    object = func_00185CF8();
    if (func_0018B728(object->pad_58) == 0)
        return 0;
    func_0018C008();
    entry = object->entries;
    for (i = 0; i < 8; i++, entry++) {
        if (entry != 0)
            func_0018C198(entry);
    }
    func_0018C330(0);
    one = 1;
    result = func_0019AE58() != one;
    func_0018C038();
    if (result == 0) {
        if (func_0018C428() == one)
            return result;
        func_0018C0A0();
    }
    return result;
}
