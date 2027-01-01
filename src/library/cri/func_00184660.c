#include "common.h"

extern const char D_0041CF88[];
extern const char D_0041CFB0[];

typedef struct Info {
    s32 type;
    s32 width;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
} Info;

typedef struct Header {
    s8 first;
    s8 second;
    u8 pad_02[0x12];
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    s8 unknown_28;
    u8 pad_29[3];
    s32 unknown_2C;
    u8 pad_30[0x10];
} Header;

void func_0018B740(const char *);
void *memset(void *, s32, u32);
void func_00190338(const u8 *, s32, Header *);
s32 func_00184808(Header *);
void func_00185770(const u8 *, u32, Info *);
s32 func_00184858(Info *);

void func_00184660(const u8 *arg0, s32 arg1, Info *arg2)
{
    Info info;
    Header header;

    if (arg0 == NULL || arg2 == NULL) {
        func_0018B740(D_0041CF88);
        return;
    }
    if (arg1 <= 0) {
        func_0018B740(D_0041CFB0);
        return;
    }
    memset(&info, 0, 36);
    func_00190338(arg0, arg1, &header);
    if (header.first == 0 || header.second == 0) {
        *arg2 = info;
        arg2->type = 0;
        return;
    }
    info.width = func_00184808(&header);
    info.a = header.unknown_14;
    info.b = header.unknown_18;
    info.c = header.unknown_20;
    info.d = header.unknown_2C;
    info.e = header.unknown_28;
    func_00185770(arg0, arg1, &info);
    info.type = func_00184858(&info);
    *arg2 = info;
}
