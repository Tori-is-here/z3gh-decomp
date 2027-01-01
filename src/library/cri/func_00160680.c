#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    void *unknown_08;
    u8 pad_0C[0x30];
    s16 unknown_3C;
    s16 unknown_3E;
} Object;

extern const char D_004191F8[];

void ADXERR_CallErrFunc1(const char *);
void func_0015E928(void *, s32, s32);

void func_00160680(Object *arg0, s32 arg1, f32 arg2, s32 arg3)
{
    s32 size;
    s32 total;
    void *stream;

    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_004191F8);
        return;
    }
    total = arg0->unknown_3C;
    stream = arg0->unknown_08;
    size = (s32)(arg2 * arg3) / 32 * arg1 * 18 / 2048;
    if (size < total)
        total = size;
    arg0->unknown_3E = total;
    if (stream != NULL)
        func_0015E928(stream, arg0->unknown_3E * 2048, arg0->unknown_3C * 2048);
}
