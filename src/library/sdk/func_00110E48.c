#include "common.h"

typedef struct File {
    s32 handle;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} File;

extern s32 D_003A30BC;
extern s32 D_003A30C8;
extern File D_0042C5C0[];

s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
void func_0010EFF0(void);
File *func_0010E9C8(void);
s32 func_001106D0(const char *, s32);
s32 WaitSema(s32);
s32 SignalSema(s32);

s32 func_00110E48(const char *arg0)
{
    File *file;
    s32 sema;
    s32 result;

    _sceFsWaitS(9);
    if (D_003A30BC == 0)
        func_0010F0E8();
    func_0010EFF0();
    file = func_0010E9C8();
    if (file == NULL)
        return -19;
    result = func_001106D0(arg0, 9);
    if (result < 0) {
        WaitSema(D_003A30C8);
        file->unknown_04 = 0;
        sema = D_003A30C8;
    } else {
        WaitSema(D_003A30C8);
        file->handle = result;
        result = file - D_0042C5C0;
        sema = D_003A30C8;
    }
    SignalSema(sema);
    return result;
}
