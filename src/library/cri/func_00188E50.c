#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

s32 func_00188EC8(s32);
void func_00188F28(void *, s32 *);
void func_00188FE0(void *, s32 *);
void func_00189000(s32, void *, s32 *);
void func_00189048(s32, s32 *);

void func_00188E50(s32 arg0, Object *arg1, s32 *arg2)
{
    *arg2 = func_00188EC8(arg1->unknown_04);
    func_00188F28(arg1, arg2);
    func_00188FE0(arg1, arg2);
    func_00189000(arg0, arg1, arg2);
    func_00189048(arg0, arg2);
}
