#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    volatile s32 unknown_04;
} Object;

extern s32 D_003DD264;

s32 func_0018B740(const char *, ...);
s32 func_0018C380(Object *);
s32 func_0018C428(void);
s32 func_0018C238(Object *);

extern const char D_0041E7F8[];

s32 func_0018C198(Object *arg0)
{
    if (D_003DD264 != 1)
        return 0;
    if (arg0 == NULL) {
        func_0018B740(D_0041E7F8);
        return 0;
    }
    if (arg0->unknown_04 != 1)
        return 0;
    if (func_0018C380(arg0) == 1)
        return 0;
    if (func_0018C428() == 1)
        return 0;
    return func_0018C238(arg0);
}
