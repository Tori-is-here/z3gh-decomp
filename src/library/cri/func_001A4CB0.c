#include "common.h"

s32 func_001A4DC8(const char *, const char *, const char *, char **, s32 *);
s32 sscanf(const char *, const char *, ...);

extern const char D_0041F578[];
extern const char D_0041F588[];
extern const char D_0041F590[];
extern const char D_0041F598[];
extern const char D_0041F5A0[];

void func_001A4CB0(const char *arg0, s64 arg1, s32 *arg2, s32 *arg3)
{
    char *text;
    s32 length;
    s64 a;
    s64 b;
    s64 c;
    s64 d;

    func_001A4DC8(arg0, D_0041F588, D_0041F578, &text, &length);
    if (text == NULL) {
        *arg2 = 0;
        *arg3 = 0x7FFFFFFF;
        return;
    }
    sscanf(text, D_0041F590, &a);
    func_001A4DC8(arg0, D_0041F598, D_0041F578, &text, &length);
    if (text == NULL) {
        *arg2 = 0x7FFFFFFF;
        return;
    }
    sscanf(text + (s32)(a * arg1), D_0041F5A0, &b, &c, &d);
    *arg2 = c;
    *arg3 = d;
}
