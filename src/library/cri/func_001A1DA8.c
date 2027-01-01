#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
} Object;

void func_001A1DF8(void *);

extern Object D_0044AA58;

void func_001A1DA8(void *arg0)
{
    func_001A1DF8(arg0);
    D_0044AA58.unknown_04--;
}
