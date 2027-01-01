#include "common.h"

typedef struct Port {
    s32 unknown_00;
    s32 *buffer;
    s32 target;
    s32 id;
    s32 opened;
    u8 pad_14[8];
} Port;

typedef struct Data {
    u8 pad_00[0x50];
    u16 modes[10];
    u8 unknown_64;
    u8 unknown_65;
    u8 pad_66[2];
    u8 count;
    u8 current;
    u8 pad_6A[7];
    u8 unknown_71;
    u8 unknown_72;
} Data;

extern Port D_00430610[][4];

Data *func_00116BF8(s32, s32);

s32 func_001171D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Data *data;

    if (D_00430610[arg0][arg1].opened == 0)
        return 0;
    data = func_00116BF8(arg0, arg1);
    if (data->unknown_72 != 1)
        return 0;
    if (data->unknown_71 == 2)
        return 0;
    switch (arg2) {
    case 1:
        if (data->unknown_65 == 0xF3)
            return 0;
        return data->unknown_65 >> 4;
    case 2:
        if (data->unknown_64 == 1)
            return 0;
        return data->modes[data->current];
    case 3:
        if (data->unknown_64 == 1)
            return 0;
        return data->current;
    case 4:
        if (data->unknown_64 == 1)
            return 0;
        if (arg3 == -1)
            return data->count;
        if (arg3 < data->count)
            return data->modes[arg3];
        return 0;
    }
    return 0;
}
