#include "common.h"

typedef struct Object {
    u8 pad_00[0x45];
    s8 unknown_45;
    s8 unknown_46;
    u8 pad_47[0x2];
    s8 unknown_49;
} Object;

void func_0015E250();
void func_001713C0();
void func_001713D8();

void func_0015E0B8(Object *arg0)
{
    s8 temp_v1;

    func_0015E250();
    func_001713C0();
    temp_v1 = arg0->unknown_49;
    if (temp_v1 == 1) {
        arg0->unknown_46 = temp_v1;
    }
    arg0->unknown_45 = 0;
    func_001713D8();
}
