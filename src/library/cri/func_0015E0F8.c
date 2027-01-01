#include "common.h"

typedef struct Object {
    u8 pad_00[0x49];
    s8 unknown_49;
} Object;

void func_0015E2B8(void *);
void func_0015E0B8(void *);
void func_001574C8(void);

void func_0015E0F8(Object *arg0)
{
    func_0015E2B8(arg0);
    func_0015E0B8(arg0);
    if (arg0->unknown_49 != 0) {
        do {
            func_001574C8();
        } while (arg0->unknown_49 != 0);
    }
}
