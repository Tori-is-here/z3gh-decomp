#include "common.h"

typedef struct Object {
    u8 pad_00[0x94];
    s32 unknown_94;
} Object;

s32 func_0016AE58(s32, s32);
void func_001555F8(const char *, s32);
void ADXERR_CallErrFunc1(const char *);

extern const char D_00418218[];
extern const char D_00418248[];

void func_00157B08(Object *arg0, s32 arg1)
{
    s32 handle = arg0->unknown_94;

    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_00418218);
        return;
    }
    if (func_0016AE58(handle, arg1) < 0)
        func_001555F8(D_00418248, arg1);
}
