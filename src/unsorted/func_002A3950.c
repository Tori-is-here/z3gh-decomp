#include "m2c_prelude.h"

typedef struct { s16 value; u8 rest[6]; } Entry;
extern Entry D_00400220[][12];
s32 func_002A3950(s32 row, s32 column, s32 kind)
{
    switch (row) {
    case 11:
        if (kind == 3) {
            row = 0x69;
            break;
        }
    default:
        row = D_00400220[row][column].value;
        break;
    }
    return row;
}
