#include "common.h"

typedef struct Slot {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[8];
} Slot;

typedef struct Data {
    u8 pad_00[0x40];
    u8 combos[8][4];
    u8 pad_60[4];
    u8 unknown_64;
    u8 pad_65[6];
    u8 unknown_6B;
    u8 pad_6C[6];
    u8 unknown_72;
} Data;

extern Slot D_00430610[][4];

Data *func_00116BF8(s32, s32);

s32 func_001170B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Data *data;

    if (D_00430610[arg0][arg1].unknown_10 == 0)
        return 0;
    data = func_00116BF8(arg0, arg1);
    if (data->unknown_72 != 1)
        return 0;
    if (data->unknown_64 < 2)
        return 0;
    if (arg2 == -1)
        return data->unknown_6B;
    if (arg2 >= data->unknown_6B)
        return 0;
    switch (arg3) {
    case -1:
        return data->combos[arg2][0];
    case 0:
        return data->combos[arg2][1];
    case 1:
        return data->combos[arg2][2];
    case 2:
        return data->combos[arg2][3];
    }
    return 0;
}
