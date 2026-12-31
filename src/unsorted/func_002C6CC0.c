#include "m2c_prelude.h"

typedef struct {
    f32 unknown_00;
    f32 unknown_04;
    f32 unknown_08;
    f32 unknown_0C;
    u8 unknown_10[0x24];
    s16 costume;
    s16 character;
    s8 unknown_38;
    u8 unknown_39[0x47];
    u8 unknown_80[0x82];
    s16 loading;
} HandMotion;

typedef struct {
    u8 unknown_000[0x3C8];
    void *request;
} MenuResources;

extern HandMotion *D_00427A54;
extern MenuResources *D_00427A58;
extern s16 D_004265B0[];

extern void *queue_file_read_by_id(s32 id, s32, s32);
extern s32 func_00248220(s32 slot, s32 character);

s32 func_002C6CC0(s32 index, s32 costume)
{
    HandMotion *motion;
    s32 result;
    s32 kind;

    index = D_004265B0[index];
    kind = costume;
    switch (index) {
    case 7:
        if (costume == 3) {
            kind = 4;
        }
        break;
    }
    D_00427A58->request = queue_file_read_by_id(12, 0, 1);
    D_00427A54->loading = 1;
    result = func_00248220(0, index);
    motion = D_00427A54;
    memset(motion, 0, 0x80);
    motion->unknown_00 = 0.0f;
    motion->unknown_04 = 1.0f;
    motion->unknown_08 = 0.0f;
    motion->unknown_0C = 1.0f;
    motion->unknown_38 = 0;
    motion->costume = kind;
    motion->character = index;
    return result;
}
