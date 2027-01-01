#include "common.h"

typedef struct Row {
    s64 first;
    s64 low;
    s64 high;
    s32 count;
    s32 pad;
} Row;

typedef struct Info {
    Row rows[6];
} Info;

typedef struct Object {
    u8 pad[12792];
    Info info;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(s32, u32);

s32 func_0019E2A8(Object *arg0, Info *arg1)
{
    s32 i;

    if (func_00191F78(arg0) != 0)
        return func_00191D58(0, 0xFF00011A);
    *arg1 = arg0->info;
    for (i = 1; i < 4; i++) {
        arg1->rows[0].first += arg1->rows[i].first;
        arg1->rows[0].low = (arg1->rows[i].low < arg1->rows[0].low) ? arg1->rows[i].low : arg1->rows[0].low;
        arg1->rows[0].high =
            (arg1->rows[0].high < arg1->rows[i].high) ? arg1->rows[i].high : arg1->rows[0].high;
        arg1->rows[0].count += arg1->rows[i].count;
    }
    return 0;
}
