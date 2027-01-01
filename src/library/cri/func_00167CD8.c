#include "common.h"

extern const char D_0041AC08[];
extern const char D_0041AC20[];
extern const char D_0041AC40[];

typedef struct Mode {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Mode;

typedef struct File {
    s8 used;
    s8 unknown_01;
    s8 state;
    s8 pad_03;
    s32 unknown_04;
    s32 sectors;
    s32 position;
    s32 count;
    s32 unknown_14;
    u8 *buffer;
    void *request;
    s32 first;
    u8 pad_24[0x20];
    Mode mode;
} File;

extern Mode D_003C9F50;
extern s32 D_003C9F54;

void func_001675D0(void *, const char *);
void *func_001652E0(void);
void func_0010AC98(u8 *, u8 *);
s32 func_00165408(void *, s32, s32, u8 *, Mode *);
void func_00165368(void *);
s32 func_00118B60(s32);
void func_00165E40(void);
void func_00165D30(void);
void func_001656D8(void *);

s32 func_00167CD8(File *arg0, s32 arg1, u8 *arg2)
{
    s32 temp;

    if (!arg0) {
        func_001675D0(arg0, D_0041AC08);
        return 0;
    }
    if (arg1 < 0) {
        func_001675D0(arg0, D_0041AC20);
        return 0;
    }
    if (!arg2) {
        func_001675D0(arg0, D_0041AC40);
        return 0;
    }
    if (arg0->state == 2)
        return 0;
    if (!arg1) {
        arg0->state = 1;
        return 0;
    }
    arg0->request = func_001652E0();
    if (!arg0->request)
        return 0;
    temp = arg0->sectors - arg0->position;
    arg0->mode.a = D_003C9F50.a;
    arg0->mode.b = D_003C9F50.b;
    arg0->mode.c = D_003C9F50.c;
    arg0->buffer = arg2;
    arg0->count = temp > arg1 ? arg1 : temp;
    func_0010AC98(arg2, (arg1 < temp ? arg1 : temp) * 2048 + arg2 - 1);
    temp = 0;
    if (temp ==
        func_00165408(arg0->request, arg0->first + arg0->position, arg0->count, arg0->buffer, &arg0->mode)) {
        func_00165368(arg0->request);
        return 0;
    }
    if (D_003C9F54 == 1) {
        func_00118B60(0);
        func_00165E40();
        func_00165D30();
        func_001656D8(arg0->request);
        func_00165368(arg0->request);
        arg0->request = 0;
        arg0->state = 1;
        arg0->position += arg0->count;
        arg0->unknown_14 = arg1;
    } else {
        arg0->state = 2;
    }
    return arg0->count;
}
