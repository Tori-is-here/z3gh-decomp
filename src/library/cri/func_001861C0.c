#include "common.h"

typedef struct Params {
    s32 unknown_00;
    s32 unknown_04;
} Params;

extern const Params D_0041D2C8;
extern const char D_0041D348[];
extern const char D_0041D350[];

s32 func_00191B38(const char *, s32);
s32 func_0018B740(const char *, ...);
s32 func_00191B48(Params *);
s32 func_00186170(s32);
s32 func_00191E08(s32, void *, s32);
void func_00186288(void);

s32 func_001861C0(s32 arg0)
{
    Params params = D_0041D2C8;

    params.unknown_04 = arg0;
    if (func_00191B38(D_0041D348, 0x32B8) != 1) {
        func_0018B740(D_0041D350);
        return -1;
    }
    if (func_00191B48(&params) != 0)
        return func_00186170(-301);
    if (func_00191E08(0, func_00186288, 0) != 0)
        return func_00186170(-303);
    return 0;
}
