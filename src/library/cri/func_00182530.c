#include "common.h"

void *func_00182588(void);
void func_00182720(void *, s32);

typedef struct Object {
    u8 pad_00[0x3B0];
    s32 unknown_3B0;
} Object;

Object *func_001825D8(void *);
s32 func_00182968(Object *);

Object *func_00182530(void)
{
    void *memory = func_00182588();
    Object *object;

    if (memory == NULL)
        return NULL;
    func_00182720(memory, 0x3F8);
    object = func_001825D8(memory);
    object->unknown_3B0 = func_00182968(object);
    return object;
}
