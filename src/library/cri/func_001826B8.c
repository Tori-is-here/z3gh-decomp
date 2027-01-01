#include "common.h"

typedef struct Object {
    u8 pad_00[0x188];
    s32 unknown_188;
} Object;

s32 func_001828E0(void *);
s32 func_00180030(s32, s32);
void func_00182980(void *);
void func_00182728(s32, s32);

s32 func_001826B8(Object *arg0)
{
    if (func_001828E0(arg0) != 0) {
        return func_00180030(0, -0xFCFDFF);
    }
    func_00182980(arg0);
    func_00182728((s32)arg0, 0x3F8);
    arg0->unknown_188 = 1;
    return 0;
}
