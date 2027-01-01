#include "common.h"

typedef struct Object {
    u8 pad_00[0x5C];
    s32 unknown_5C;
} Object;

void func_00153988(void);
void func_0015E190(void *);
void func_001539A0(void);

s32 func_0015E1C8(Object *arg0)
{
    func_00153988();
    func_0015E190(arg0);
    arg0->unknown_5C = 0xFFFFF;
    func_001539A0();
    return 1;
}
