#include "m2c_prelude.h"

typedef struct Change {
    s32 kind;
    s32 before;
    s32 result;
    s32 animation;
} Change;

typedef struct Actor {
    u8 unknown_00[0x10];
    s16 kind;
    u8 unknown_12[2];
    s16 animation;
    s16 next_animation;
    u8 unknown_18[6];
    s16 seconds;
    u8 unknown_20[4];
    s32 time;
    s32 limit;
    u8 unknown_2C[8];
    s16 count;
    s16 history[1];
    s16 unknown_38[6];
} Actor;

extern u8 *g_render_data_base;

static inline void update_timer(Actor *actor)
{
    if (*(s16 *)(g_render_data_base + 0x7E2) == 0 || *(s16 *)(g_render_data_base + 0x7E2) == 2)
        return;
    switch (actor->kind) {
    case 42:
    case 43:
        break;
    default:
        return;
    }
    if (actor->seconds != 1)
        return;
    actor->seconds = actor->time / 1000;
    actor->time %= 1000;
    if (actor->time == 0)
        actor->time = 1000;
    else
        actor->seconds++;
    actor->limit = 1000;
}

void func_001CA620(Actor *actor)
{
    Change changes[10] = {{0, 167, 68, 0},  {7, 171, 69, 1}, {0, 175, 70, 0}, {7, 181, 71, 2},
                          {6, 150, 64, 0},  {9, 158, 65, 1}, {0, 187, 72, 0}, {7, 192, 73, 1},
                          {16, 197, 76, 0}, {-1, 0, -1, -1}};
    Change *change = changes;
    s32 i;

    update_timer(actor);
    for (; change->kind != -1; change++) {
        if (change->kind == actor->kind) {
            for (i = 0; i < actor->count; i++) {
                if (actor->history[i] == change->before) {
                    actor->count = 1;
                    actor->history[0] = change->before;
                    actor->unknown_38[0] = 0;
                    actor->unknown_38[1] = 0;
                    actor->unknown_38[2] = 0;
                    actor->unknown_38[3] = 0;
                    actor->unknown_38[4] = 0;
                    actor->unknown_38[5] = 0;
                    actor->kind = change->result;
                    actor->animation = change->animation;
                    actor->next_animation = change->animation;
                    return;
                }
            }
        }
    }
}
