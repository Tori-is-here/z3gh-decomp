#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Stage {
    u8 unknown_0000[0x11D4];
    s32 id;
    u8 unknown_11D8[4];
    s32 unknown_11DC;
    s8 kind;
    s8 index;
    s8 unknown_11E2[5];
    u8 unknown_11E7[0x1D];
    s8 count;
} Stage;

typedef struct Record {
    u8 unknown_0000[0x80];
    u8 unknown_0080[0x1190];
} Record;

extern Record D_0049C020[];
extern void *memset(void *, s32, u32);
extern void func_001F3320(s32);
extern void func_0029F110(void);
extern s32 func_0029F020(s32, u32, s32, Vector *, f32);

static inline s32 get_file(s32 index)
{
    s32 files[38] = {100, 104, 100, 104, 106, 106, 106, 100, 104, 106, 100, 100, 100,
                     100, 104, 106, 106, 106, 100, 100, 102, 102, 102, 104, 104, 104,
                     104, 104, 106, 106, 106, 106, 102, 102, 106, 106, 100, 104};

    return files[index];
}

void func_002B01A0(s32 index, Stage *stage)
{
    s16 *values;
    s32 i;
    s32 file;

    memset(stage, 0, 0x80);
    file = get_file(index);
    stage->unknown_11DC = 0;
    stage->id = index + (file << 16);
    func_001F3320(index);
    if ((stage->id >> 16) == 0x66)
        stage->kind = 1;
    else if (index != 0x22)
        stage->kind = 0;
    else
        stage->kind = 2;
    stage->index = index;
    stage->unknown_11E2[0] = 0;
    stage->unknown_11E2[1] = 0;
    stage->unknown_11E2[2] = 0;
    stage->unknown_11E2[3] = 0;
    stage->unknown_11E2[4] = 0;
    values = (s16 *)((u8 *)&D_0049C020[index] + 0x1270);
    for (i = 0; i < 7; i++) {
        if (values[i] > 0)
            values[i] &= 0xFFF;
    }
    stage->count = 7;
    {
        Vector position = {0.0f, 0.0f, 0.0f, 1.0f};

        func_0029F110();
        func_0029F020(stage->id, 0, 0, &position, 1500.0f);
    }
}
