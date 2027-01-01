#include "common.h"

typedef struct Inner {
    u8 pad_00[0x28];
    void *unknown_28;
} Inner;

typedef struct Object {
    u8 pad_00[0x8];
    void *unknown_08;
    u8 pad_0C[0x88];
    Inner *unknown_94;
} Object;

s32 func_0015EAF8(void *);

s32 func_00162C90(Object *arg0)
{
    if (arg0 == NULL)
        return 0;
    if (arg0->unknown_08 == NULL) {
        if (arg0->unknown_94 == NULL)
            return 0;
        if (arg0->unknown_94->unknown_28 != NULL)
            return func_0015EAF8(arg0->unknown_94->unknown_28);
        return 0;
    }
    return func_0015EAF8(arg0->unknown_08);
}
