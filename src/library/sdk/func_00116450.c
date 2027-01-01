#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Entry;
extern Entry *D_003A46E8;
extern u32 D_003A46EC;
extern Entry D_00430388[];
s32 func_00116450(s32 arg0)
{
    Entry *table;
    u32 count;
    if (arg0 < 0) {
        table = D_00430388;
        arg0 &= 0x7FFFFFFF;
        count = 0x20;
    } else {
        table = D_003A46E8;
        count = D_003A46EC;
    }
    if ((u32)arg0 >= count)
        return -0x69;
    table[arg0].unknown_00 = 0;
    return 0;
}
