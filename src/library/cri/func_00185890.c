#include "common.h"

s32 func_001A3050(void *, s32, s32 *);

static __inline__ s32 convert(s32 value)
{
    switch (value) {
    case 1:
        return 33;
    case 3:
        return 65;
    case 0:
    case 2:
    case 4:
    case 5:
    default:
        return 17;
    }
}

s32 func_00185890(void *arg0)
{
    s32 value;
    if (func_001A3050(arg0, 0xE0, &value) == 0)
        return 17;
    return convert(value);
}
