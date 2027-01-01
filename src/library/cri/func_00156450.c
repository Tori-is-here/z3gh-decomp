#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    void *unknown_04;
    s32 unknown_08;
    u8 pad_0C[0xC];
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    u8 pad_24[0x8];
    s32 unknown_2C;
} Object;

Object *func_001563F8(void);
void *func_0015DF68(s32, s32);
void ADXERR_CallErrFunc1(const char *);

extern const char D_00417D70[];
extern const char D_00417DA8[];

Object *func_00156450(void)
{
    Object *object = func_001563F8();

    if (object == NULL) {
        ADXERR_CallErrFunc1(D_00417D70);
        return NULL;
    }
    object->unknown_04 = func_0015DF68(0, 0x100);
    if (object->unknown_04 == NULL) {
        ADXERR_CallErrFunc1(D_00417DA8);
        return NULL;
    }
    object->unknown_01 = 1;
    object->unknown_18 = 0;
    object->unknown_1C = 0;
    object->unknown_20 = 0;
    object->unknown_02 = 0;
    object->unknown_08 = 0;
    object->unknown_03 = 0;
    object->unknown_2C = 0x200;
    object->unknown_00 = 1;
    return object;
}
