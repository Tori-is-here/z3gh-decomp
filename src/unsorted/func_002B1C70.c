#include "m2c_prelude.h"

typedef struct Item { s32 unknown_00; u8 *data; s32 record; s32 unknown_0C, unknown_10; s32 flags; u8 unknown_18[0xC]; f32 time; f32 scale[2]; u8 unknown_30[0x20]; f32 size[4]; f32 left_top[4]; f32 right_bottom[4]; f32 center[4]; u8 unknown_90[0x40]; } Item;
extern Item D_005710B0[][2];
extern f32 D_004284C0;
s32 func_002B1C70(s32 **task, u8 *context)
{
    s32 *arguments = *task;
    s32 number = (*(s32 **)(context + 0x2C))[3];
    Item *item = &D_005710B0[arguments[0]][number];
    u8 *data = item->data;
    s16 *record = (s16 *)(data + ((s32 *)(data + *(s32 *)(data + 0x14)))[item->record]);
    f32 rate;
    f32 time;

    time = item->time;
    if (time <= 0.0f) {
        task[4] = 0;
        return 1;
    }
    rate = 1.0f / time;
    if (!(rate < 1.0f))
        rate = 1.0f;
    if (arguments[3] == 3)
        rate = 0.0f;
    else
        item->time = time - D_004284C0;
    item->size[0] += rate * (record[8] * item->scale[0] - item->size[0]);
    item->size[1] += rate * (record[9] * item->scale[1] - item->size[1]);
    if (item->flags & 1) {
        item->left_top[0] = item->center[0] - 0.5f * item->size[0];
        item->right_bottom[0] = item->center[0] + 0.5f * item->size[0];
    } else {
        item->right_bottom[0] = item->left_top[0] + item->size[0];
    }
    if (item->flags & 2) {
        item->left_top[1] = item->center[1] - 0.5f * item->size[1];
        item->right_bottom[1] = item->center[1] + 0.5f * item->size[1];
    } else {
        item->right_bottom[1] = item->left_top[1] + item->size[1];
    }
    return 3;
}
