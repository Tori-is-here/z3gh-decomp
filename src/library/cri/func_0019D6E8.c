#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    void *unknown_31E8;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(void *, u32);
void func_0019D678(void *, s32 *);
s32 func_0019D788(void *, s32, s32 *, s32 *);

s32 func_0019D6E8(Object *object, s32 id, s32 *first, s32 *second)
{
    s32 info[1];

    *second = 0;
    if (func_00191F78(object))
        return func_00191D58(0, 0xFF000156);
    else {
        void **handle = &object->unknown_31E8;
        func_0019D678(*handle, info);
        if (info[0] == 0) {
            return 0;
        }
        func_0019D788(*(&object->unknown_31E8), id, first, second);
        return 0;
    }
}
