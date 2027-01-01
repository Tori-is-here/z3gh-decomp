#include "common.h"

typedef struct Object {
    s8 unknown_00;
    u8 pad_01[0x1];
    u8 unknown_02;
} Object;

void func_00167A08(void *);
void func_00167E80();

void func_00167BB0(Object *arg0)
{
    if (arg0 != NULL) {
        if ((u8)arg0->unknown_02 >= 2U) {
            func_00167E80();
        }
        arg0->unknown_00 = 0;
        func_00167A08(arg0);
    }
}
