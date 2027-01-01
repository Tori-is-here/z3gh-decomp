#include "common.h"

typedef struct Object {
    u8 pad_00[0x288];
    s32 unknown_288;
    s32 unknown_28C;
    s32 unknown_290;
} Object;

s32 func_0019E828(Object *arg0, s32 arg1)
{
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0;

    temp_a1 = arg0->unknown_288;
    temp_v0 = temp_a1 + arg0->unknown_28C;
    temp_a1_2 = temp_a1 + arg0->unknown_290;
    {
        s32 result;
        if (!(arg1 >= temp_v0)) {
            result = temp_v0;
        } else {
            result = (arg1 < temp_a1_2) ? temp_a1_2 : 0x7FFFFFFF;
        }
        return result;
    }
}
