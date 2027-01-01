#include "common.h"

typedef struct Object {
    s8 *unknown_00;
    s32 unknown_04;
} Object;

void func_0016AB30(s32);
void func_0016AB60(s8 *);

void func_0015F0E8(Object *arg0)
{
    if (arg0 != NULL) {
        func_0016AB30(arg0->unknown_04);
        func_0016AB60(arg0->unknown_00);
        return;
    }
    func_0016AB30((s32)arg0);
    func_0016AB60(NULL);
}
