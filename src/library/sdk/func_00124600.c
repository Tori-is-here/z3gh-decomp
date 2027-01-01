#include "common.h"

typedef struct Object {
    u8 pad_00[0x30];
    s32 unknown_30;
    const char *unknown_34;
} Object;

s32 strcmp_00128290(const char *, const char *);

extern const char D_00416250[];
extern const char D_00416240[];

const char *func_00124600(Object *arg0, s32 arg1, const char *arg2)
{
    if (arg2 != NULL) {
        if (strcmp_00128290(arg2, D_00416250) != 0 && strcmp_00128290(arg2, D_00416240) != 0)
            return NULL;
        arg0->unknown_30 = arg1;
        arg0->unknown_34 = arg2;
    }
    return D_00416250;
}
