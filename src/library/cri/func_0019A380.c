#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

s32 func_00199EC0(void *);
s32 func_00199E08(void *);
s32 func_0019C5C0(void);
s32 func_00107BA0(void);
s32 func_00107C88(u8 *);
void func_0019A408(void *);

void func_0019A380(Object *arg0)
{
    s32 temp_s0;

    if (func_00199EC0(arg0) == 0) {
        return;
    }
    temp_s0 = arg0->unknown_1C70;
    func_00199E08(temp_s0 + 0x1038);
    if (func_0019C5C0() != 1) {
        func_00107BA0();
        return;
    }
    func_00107C88(temp_s0 + 0xFF0);
    func_0019A408(arg0);
}
