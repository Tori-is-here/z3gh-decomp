#include "common.h"

typedef struct Params {
    volatile f32 rate;
    s32 unknown_04;
    s32 unknown_08;
    void *unknown_0C;
} Params;

typedef struct Object {
    s32 unknown_00;
    Params params;
    u8 pad_14[0x24];
    s32 unknown_38;
    s32 unknown_3C;
    u8 pad_40[0x1C];
    s32 unknown_5C;
} Object;

Object *func_00185CF8(void);
void *memset(void *, s32, u32);
void func_0018C330(s32);

void func_00185EE0(Params *arg0)
{
    Object *object;
    Params *params;

    object = func_00185CF8();
    memset(object, 0, 0x162C);
    func_0018C330(0);
    object->unknown_5C = 0;
    params = &object->params;
    if (arg0 != 0) {
        params->unknown_0C = arg0->unknown_0C;
        params->rate = arg0->rate;
        params->unknown_04 = arg0->unknown_04;
        params->unknown_08 = arg0->unknown_08;
    } else {
        params->unknown_04 = 1;
        params->unknown_0C = 0;
        params->rate = 59.94f;
        params->unknown_08 = 1;
    }
    object->unknown_38 = 1;
    object->unknown_3C = 1;
}
