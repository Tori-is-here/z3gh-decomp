#include "common.h"

typedef struct Defaults {
    s32 words[16];
} Defaults;

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0x14];
    Defaults defaults;
    u8 unknown_58[1];
} Object;

extern Defaults D_00439490;

void func_00177028(Object *);
void func_0017C570(u8 *);

Object *func_0017C6B0(Object *arg0)
{
    arg0->defaults = D_00439490;
    func_00177028(arg0);
    func_0017C570(arg0->unknown_58);
    arg0->unknown_00 = 2;
    return arg0;
}
