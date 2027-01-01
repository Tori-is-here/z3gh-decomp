#include "common.h"

typedef struct Object {
    u8 pad_00[0x35C];
    s32 unknown_35C;
    s32 unknown_360;
    s32 unknown_364;
    u8 pad_368[0x2C];
    s32 unknown_394;
} Object;

extern const char D_0041C980[];
extern const char D_0041C988[];

s32 strncmp_001287D8(const char *, const char *, u32);
s32 func_00122138(const char *);
s32 func_0017F170(const char *);

s32 func_00181BE0(Object *arg0, const char *arg1, s32 arg2)
{
    s32 i;

    arg1 += 4;
    arg2 -= 4;
    for (i = 0; i < arg2; i++) {
        const char *text = arg1 + i;
        if (strncmp_001287D8(text, D_0041C980, 7) == 0) {
            arg0->unknown_394 = func_00122138(text + 16) != 0 ? 3 : 0;
        }
        if (strncmp_001287D8(text, D_0041C988, 7) == 0) {
            arg0->unknown_35C = func_00122138(text + 16);
            arg0->unknown_360 = func_00122138(text + 24);
            arg0->unknown_364 = func_00122138(text + 32);
        }
        if (func_0017F170(text) != 0)
            break;
    }
    return 0;
}
