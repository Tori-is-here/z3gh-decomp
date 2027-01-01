#include "common.h"

typedef struct Plane {
    s32 words[3];
} Plane;

typedef struct Object {
    u8 pad_00[0x3B0];
    s32 unknown_3B0;
    s32 unknown_3B4;
    Plane planes[4];
    s32 unknown_3E8;
    s32 unknown_3EC;
    s32 unknown_3F0;
} Object;

s32 func_001767D8(void);
void func_001769E0(s32, s32, s32, s32, s32);
void func_00176A08(s32, s32, s32);
void func_00176A58(s32, s32);
void func_00176A30(s32, s32, s32 *);
void func_00182A70(Object *);

s32 func_001829B0(Object *arg0, s32 arg1)
{
    s32 i;

    if (func_001767D8() != 0) {
        for (i = 0; i < 4; i++) {
            Plane *plane = &arg0->planes[i];
            func_001769E0(arg0->unknown_3B0, i, plane->words[0], plane->words[1], plane->words[2]);
        }
        func_00176A08(arg0->unknown_3B0, arg0->unknown_3E8, arg0->unknown_3EC);
        func_00176A58(arg0->unknown_3B0, arg1);
        func_00176A30(arg0->unknown_3B0, 0, &arg0->unknown_3F0);
        func_00182A70(arg0);
        return 0;
    }
    return -1;
}
