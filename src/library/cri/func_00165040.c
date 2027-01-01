#include "common.h"

typedef struct Methods {
    u8 pad_00[0x60];
    s32 (*unknown_60)(void *, s32, s32, s32);
} Methods;

typedef struct Object {
    Methods *methods;
    void *unknown_04;
} Object;

void func_001631A0(const char *);

extern const char D_0041A400[];

s64 func_00165040(Object *arg0)
{
    s64 result = 0;

    if (arg0 == NULL) {
        func_001631A0(D_0041A400);
        return 0;
    }
    if (arg0->methods->unknown_60 != NULL) {
        result = ((s64)arg0->methods->unknown_60(arg0->unknown_04, 200, 0, 0) << 32) +
                 (u32)arg0->methods->unknown_60(arg0->unknown_04, 201, 0, 0);
    }
    return result;
}
