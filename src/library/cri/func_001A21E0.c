#include "common.h"

typedef struct Data {
    u8 pad_00[0x4C];
    char unknown_4C[12];
} Data;

typedef struct Text {
    char text[12];
} Text;

typedef struct Object {
    u8 pad_00[0x4];
    Data *unknown_04;
} Object;

s32 memcmp(const void *, const void *, u32);
void *memset(void *, s32, u32);
s32 func_001A1E88(Object *);

s32 func_001A21E0(Object *arg0, char *arg1)
{
    Data *data = arg0->unknown_04;

    if (func_001A1E88(arg0) == 0)
        return 0;
    memset(arg1, 0, 13);
    *(Text *)arg1 = *(Text *)data->unknown_4C;
    return 1;
}
