#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x30];
    void *player;
} Object;

s32 func_00188190(Object *);
void func_0018B740(const char *);
void func_0019DDF8(void *, s32, s32);

extern const char D_0041DA38[];

void func_00188310(Object *arg0, s32 arg1)
{
    void *player;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041DA38);
        return;
    }
    player = arg0->player;
    if (arg1 == 0) {
        func_0019DDF8(player, 15, 0);
        return;
    }
    if (arg1 == 1) {
        func_0019DDF8(player, 15, 1);
        return;
    }
    if (arg1 == 2) {
        if (arg0->unknown_0C == 1) {
            func_0019DDF8(player, 15, 2);
            return;
        }
        func_0019DDF8(player, 15, 1);
        return;
    }
    if (arg1 != 3)
        return;
    func_0019DDF8(player, 15, 5);
    func_0019DDF8(player, 71, 1);
}
