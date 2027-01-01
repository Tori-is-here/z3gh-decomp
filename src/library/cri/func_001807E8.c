#include "common.h"

typedef struct Range {
    s32 start;
    s32 size;
} Range;

typedef struct Interface Interface;
typedef struct Methods {
    u8 pad_00[0x18];
    s32 (*unknown_18)(Interface *, s32, s32, Range *);
    s32 (*unknown_1C)(Interface *, s32, Range *);
} Methods;

struct Interface {
    Methods *methods;
};

s32 func_0017F170(s32);

s32 func_001807E8(Interface *arg0)
{
    Range range;

    arg0->methods->unknown_18(arg0, 1, 0x7FFFFFFF, &range);
    arg0->methods->unknown_1C(arg0, 1, &range);
    if (range.size < 4)
        return 0;
    return func_0017F170(range.start);
}
