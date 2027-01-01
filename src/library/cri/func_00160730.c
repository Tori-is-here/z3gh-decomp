#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    void *unknown_08;
    u8 pad_0C[0x30];
    s16 unknown_3C;
    s16 unknown_3E;
} Object;

void ADXERR_CallErrFunc1(const char *);
void func_0015E928(void *, s32, s32);

extern const char D_00419228[];

void func_00160730(Object *arg0)
{
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_00419228);
        return;
    }
    arg0->unknown_3E = (f32)arg0->unknown_3C * 0.85f;
    if (arg0->unknown_08 != NULL)
        func_0015E928(arg0->unknown_08, arg0->unknown_3E << 11, arg0->unknown_3C << 11);
}
