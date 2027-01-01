#include "common.h"

typedef struct Object {
    s32 unknown_000;
    u32 unknown_004;
    u32 unknown_008;
    u8 pad_00C[0xFC];
    s64 unknown_108;
    u8 pad_110[8];
    s64 unknown_118;
    s64 unknown_120;
    s64 unknown_128;
    u8 pad_130[0x58];
    s64 unknown_188;
    s32 unknown_190;
    s32 unknown_194;
    s32 unknown_198;
    s32 unknown_19C;
    s32 unknown_1A0;
    s32 unknown_1A4;
    s32 unknown_1A8;
    s32 unknown_1AC;
    s32 unknown_1B0;
    s32 unknown_1B4;
    s32 unknown_1B8;
} Object;

s32 sprintf_00127DD8(char *, const char *, ...);
char *strcpy_001283D8(char *, const char *);

extern s32 D_003DE8C0;
extern s32 D_003DEB38;
extern char *D_003DEB3C;
extern char *D_003DEB44;
extern char *D_003DEB48;
extern const char D_0041EF98[];

#define PERMILLE(part, whole) ((f64)(part) / (f64)(whole) * 1000.0 + 0.5)
#define FLOOR(value) ((f64)(s32)(value) > (value) ? (s32)(value) - 1 : (s32)(value))

void func_001A11A0(Object *arg0)
{
    char text[256];
    s32 length;

    if (D_003DEB3C != 0) {
        length = sprintf_00127DD8(
            text, D_0041EF98, arg0, arg0->unknown_118 / arg0->unknown_120,
            (s64)FLOOR(PERMILLE(arg0->unknown_118, arg0->unknown_120)), arg0->unknown_118 >> 32,
            arg0->unknown_118, arg0->unknown_118 & 0x7FFFFFFF, arg0->unknown_188, arg0->unknown_108,
            arg0->unknown_128, arg0->unknown_108 - arg0->unknown_128, arg0->unknown_188 - arg0->unknown_128,
            (s64)arg0->unknown_1AC, (s64)arg0->unknown_1B0, (s64)arg0->unknown_1B4, (s64)arg0->unknown_1B8,
            (u64)arg0->unknown_004, (u64)arg0->unknown_008, (s64)arg0->unknown_19C, (s64)arg0->unknown_1A0,
            (s64)arg0->unknown_190, (s64)arg0->unknown_194, (s64)arg0->unknown_198, (s64)arg0->unknown_1A4,
            (s64)arg0->unknown_1A8, (s64)D_003DE8C0);
        strcpy_001283D8(D_003DEB44, text);
        D_003DEB44 += length;
        if (D_003DEB44 >= D_003DEB3C + D_003DEB38 - 1024)
            D_003DEB44 = D_003DEB48;
    }
}
