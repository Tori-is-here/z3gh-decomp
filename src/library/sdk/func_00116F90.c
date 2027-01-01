#include "common.h"

typedef struct Slot {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[8];
} Slot;

typedef struct Data {
    u8 pad_00[0x30];
    u8 actuators[4][4];
    u8 pad_40[0x24];
    u8 unknown_64;
    u8 pad_65[5];
    u8 unknown_6A;
    u8 pad_6B[7];
    u8 unknown_72;
} Data;

extern Slot D_00430610[][4];

Data *func_00116BF8(s32, s32);

s32 func_00116F90(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Data *data;

    if (D_00430610[arg0][arg1].unknown_10 == 0)
        return 0;
    data = func_00116BF8(arg0, arg1);
    if (data->unknown_72 != 1)
        return 0;
    if (data->unknown_64 < 2)
        return 0;
    if (arg2 >= data->unknown_6A)
        return 0;
    if (arg2 == -1)
        return data->unknown_6A;
    switch (arg3) {
    case 1:
        return data->actuators[arg2][0];
    case 2:
        return data->actuators[arg2][1];
    case 3:
        return data->actuators[arg2][2];
    case 4:
        return data->actuators[arg2][3];
    }
    return 0;
}
