#include "common.h"

extern const char D_00417BC0[];
extern const char D_00417BF0[];
extern const char D_00417C18[];
extern const char D_00417C48[];

typedef struct Work {
    struct Work *unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    u8 pad_0C[2];
    s8 unknown_0E;
    s8 unknown_0F;
    char name[0x100];
    s32 position;
    s32 size;
    u8 pad_118[4];
} Work;

extern s32 D_003B9284;
extern s32 D_003B927C;
extern Work *D_003B8D50[];
extern void *D_003B9280;
extern s32 D_003B9288;
extern s32 D_003B928C;

void ADXERR_CallErrFunc1(const char *);
s32 func_00155AA8(s32, Work *);
void *memset(void *, s32, u32);
void *func_00156710(s32, s32);
s32 func_001572C0(s32, s32, char *, s32 *, s32 *, s32 *);
void *func_00156598(const char *, s32);
char *strncpy_00128990(char *, const char *, u32);
s32 func_00156C70(void *, s32, s32);
void func_00156820(void *);

s32 func_00155D30(s32 arg0, s32 arg1, s32 arg2, const char *arg3, s32 arg4, Work *arg5, s32 arg6, s32 arg7,
                  s32 arg8)
{
    s32 size;
    s32 other;
    s32 result;

    if (arg6 == 0) {
        ADXERR_CallErrFunc1(D_00417BC0);
        return -3;
    }
    if (arg7 <= 0) {
        ADXERR_CallErrFunc1(D_00417BF0);
        return -3;
    }
    result = func_00155AA8(arg0, arg5);
    if (result < 0)
        return result;
    if (D_003B9284 >= 0) {
        ADXERR_CallErrFunc1(D_00417C18);
        return -1;
    }
    D_003B9284 = arg0;
    D_003B927C = 0;
    memset(arg5, 0, 0x11C);
    D_003B8D50[arg0] = arg5;
    arg5->unknown_00 = 0;
    if (arg3 == NULL) {
        D_003B9280 = func_00156710(arg1, arg2);
        if (D_003B9280 == NULL) {
            ADXERR_CallErrFunc1(D_00417C48);
            return -1;
        }
        result = func_001572C0(arg1, arg2, arg5->name, &arg4, &size, &other);
        if (result < 0)
            return result;
        arg5->size = size;
    } else {
        D_003B9280 = func_00156598(arg3, arg4);
        if (D_003B9280 == NULL) {
            ADXERR_CallErrFunc1(D_00417C48);
            return -1;
        }
        strncpy_00128990(arg5->name, arg3, 0x100);
    }
    arg5->unknown_0E = 0;
    arg5->unknown_0F = arg8;
    arg5->position = arg4;
    D_003B9288 = arg6;
    D_003B928C = arg7 / 2048;
    result = func_00156C70(D_003B9280, D_003B928C, D_003B9288);
    if (result < 0) {
        func_00156820(D_003B9280);
        return result;
    }
    arg5->unknown_08 = 0;
    return 0;
}
