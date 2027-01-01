#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Stream *, s32);
} Methods;

typedef struct Object {
    u8 pad_00[0x14];
    Stream *unknown_14;
} Object;

extern const char D_004192E8[];

void ADXERR_CallErrFunc1(const char *);
s8 ADXT_GetStat(Object *);
s32 ADXT_GetNumChan(Object *);
s32 ADXT_GetSfreq(Object *);

f32 func_001608D8(Object *arg0)
{
    f32 result = 0.0f;
    s32 size;
    s32 channels;
    s32 rate;

    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_004192E8);
        return -1.0f;
    }
    if (ADXT_GetStat(arg0) >= 2 && arg0->unknown_14 != NULL) {
        size = arg0->unknown_14->methods->unknown_24(arg0->unknown_14, 1);
        channels = ADXT_GetNumChan(arg0);
        rate = ADXT_GetSfreq(arg0);
        result = (f32)(size / (channels * 18) * 32) / (f32)rate;
    }
    return result;
}
