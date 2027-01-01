#include "common.h"

typedef struct Inner {
    u8 pad_00[0x28];
    void *unknown_28;
} Inner;

typedef struct Object {
    u8 pad_00[0x44];
    void *unknown_44;
    u8 pad_48[0x4];
    Inner *unknown_4C;
} Object;

s32 func_0018C718(void *);

s32 func_00188B78(Object *arg0)
{
    void *first;
    Inner *inner;

    if (arg0 == NULL)
        return 0;
    first = arg0->unknown_44;
    inner = arg0->unknown_4C;
    if (first == NULL) {
        if (inner == NULL)
            return 0;
        if (inner->unknown_28 != NULL)
            return func_0018C718(inner->unknown_28);
        return 0;
    }
    return func_0018C718(first);
}
