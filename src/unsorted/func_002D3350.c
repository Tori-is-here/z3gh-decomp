#include "m2c_prelude.h"

typedef struct Input {
    s16 kind;
    s16 angle;
    s16 unknown_04;
    s16 unknown_06;
} Input;
typedef struct Actor {
    u8 unknown_0000[0xCB2];
    u8 state;
    u8 unknown_0CB3[0x6AD];
    u8 query[4];
} Actor;
typedef struct Lesson {
    Actor *actor;
    u8 unknown_04[0x1C];
    s32 count;
} Lesson;
extern Lesson *D_004284E8;
extern s32 func_002D2B50(u8 *, Input *);

s32 func_002D3350(void)
{
    Input inputs[4] = {{0, 1}, {0, 2}, {0, 3}, {0, 6}};
    s32 *count = &D_004284E8->count;
    u8 *query = D_004284E8->actor->query;
    s32 i;

    if (D_004284E8->actor->state == 64) {
        for (i = 0; i < 4; i++) {
            if (func_002D2B50(query, &inputs[i]))
                (*count)++;
        }
    }
    if (*count >= 1)
        return 1;
    return 0;
}
