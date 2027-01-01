#include "common.h"

typedef struct Object {
    u8 pad_00[0x5C];
    s32 unknown_5C;
} Object;

void func_00153988();
void func_001539A0();
void func_0015E190(void *);

s32 func_0015E208(Object *arg0, s32 arg1)
{
    func_00153988();
    func_0015E190(arg0);
    arg0->unknown_5C = arg1;
    func_001539A0();
    return 1;
}
