#include "common.h"

typedef struct Info {
    s32 first;
    s32 size;
    s32 words[7];
} Info;

typedef struct Mode {
    s8 a;
    s8 b;
    s8 c;
    s8 d;
} Mode;

typedef struct Prefix {
    char text[4];
    char end;
} Prefix;

extern char D_003CA068[];
extern const char D_0041ACA0[];

s32 strcasecmp(const char *, const char *);
s32 func_0016A388(const char *, s32);
void *memset(void *, s32, u32);
void func_00168220(const char *, char *);
void func_001661B8(s32);
s32 func_00118B60(s32);
s32 func_00167600(Info *, const char *);
s32 func_00119598(s32, s32, s32, Mode *);

s32 func_00168588(const char *arg0, s32 arg1)
{
    Info info;
    Mode mode;
    char prefix[8];

    *(Prefix *)prefix = *(Prefix *)arg0;
    prefix[4] = 0;
    if (strcasecmp(prefix, D_0041ACA0) == 0)
        return func_0016A388(arg0 + 4, arg1);
    memset(D_003CA068, 0, 128);
    func_00168220(arg0, D_003CA068);
    func_001661B8(0x9000);
    while (func_00118B60(1) == 1) {
    }
    func_001661B8(0x9001);
    func_001661B8(0x9100);
    if (func_00167600(&info, D_003CA068) == 0) {
        func_001661B8(0x9101);
        return 0;
    }
    func_001661B8(0x9102);
    mode.b = 1;
    mode.a = 0;
    mode.c = 0;
    mode.d = 0;
    func_001661B8(0x9200);
    if (func_00119598(info.first, 2, arg1, &mode) == 0) {
        func_001661B8(0x9201);
        return 0;
    }
    func_001661B8(0x9202);
    func_001661B8(0x9300);
    while (func_00118B60(1) == 1) {
    }
    func_001661B8(0x9301);
    return 1;
}
