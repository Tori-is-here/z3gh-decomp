#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    void *unknown_AC;
} Object;

typedef union Value {
    s32 integer;
    f32 number;
} Value;

void func_001A4568(void *, s32 *, s32 *);

static inline void store_pair(Value *target_0, Value value_0, Value *target_1, Value value_1)
{
    target_0->integer = value_0.integer;
    do {
        target_1->integer = value_1.integer;
    } while (0);
}

void func_00189D50(Object *arg0, Value *arg1, Value *arg2)
{
    Value first;
    Value second;

    func_001A4568(arg0->unknown_AC, &first.integer, &second.integer);
    store_pair(arg1, first, arg2, second);
}
