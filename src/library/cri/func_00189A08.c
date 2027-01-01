#include "common.h"

typedef struct Object {
    u8 pad_00[0x190];
    s32 unknown_190;
} Object;

void func_00189A50();
void func_00189C00(void *);

void func_00189A08(Object *arg0)
{
    if (arg0->unknown_190 == 0) {
        return;
    }
    func_00189A50();
    func_00189C00(arg0);
}
