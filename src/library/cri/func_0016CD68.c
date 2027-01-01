#include "common.h"

typedef struct Object {
    u8 pad_00[0x3];
    s8 unknown_03;
    void *unknown_04;
} Object;

typedef struct Object2 {
    u8 pad_00[0xE8];
    s32 unknown_E8;
    s32 unknown_EC;
    s32 unknown_F0;
} Object2;

void ADXERR_CallErrFunc1(s8 *);
void adxt_stop(void *);
void func_0016CEA0(s32);
void func_0016C488(s32, s32);
void func_0016D048(s32, s32);
void func_0016C510(s32);
void func_001592F0(void);
s32 func_0016C5C8(s32, s32);
void func_0016CBA0(s32, s32, s32);
void func_0016CF70(void *);
void func_0016CFF8(void *, s16);
void func_0016CFE0(void *);
void func_0016D030(void *);
void func_00159308(void);

extern void (*D_003B7894)(void *, s16);
extern void (*D_003B7898)(void *);
extern void (*D_003C3DE8)(void *);
extern void (*D_003C7978)(void *);
extern s8 D_0041BCF0;
extern s8 D_0041BD30;

void func_0016CD68(Object *arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;
    Object2 *temp_s1;

    if (arg0->unknown_03 < 2) {
        ADXERR_CallErrFunc1(&D_0041BCF0);
        return;
    }
    adxt_stop(arg0);
    func_0016CEA0(arg0);
    func_0016C488(func_0016D048, 0);
    func_0016C510(0);
    temp_s1 = (*(void **)((u8 *)arg0->unknown_04 + 4));
    func_001592F0();
    temp_v0 = func_0016C5C8(arg1, arg2);
    if (temp_v0 == 0) {
        ADXERR_CallErrFunc1(&D_0041BD30);
        return;
    }
    func_0016CBA0(temp_v0, temp_s1->unknown_EC, temp_s1->unknown_F0);
    temp_s1->unknown_E8 = temp_v0;
    D_003C7978 = func_0016CF70;
    D_003B7894 = func_0016CFF8;
    D_003B7898 = func_0016CFE0;
    D_003C3DE8 = func_0016D030;
    func_00159308();
}
