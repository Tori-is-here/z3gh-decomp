#include "m2c_prelude.h"

typedef struct Motion {
    s32 length;
    s32 unknown_04[3];
} Motion;

typedef struct MotionTable {
    u8 unknown_00[0x18];
    Motion *motions;
} MotionTable;

typedef struct Item {
    s32 unknown_00[2];
    s32 frame;
    s32 unknown_0C;
    s32 motion;
    s32 unknown_14[2];
    s32 frames[3];
    s32 unknown_28[2];
} Item;

typedef struct Work {
    u8 unknown_00[0x2C];
    MotionTable *table;
    u8 unknown_30[0x30];
    Item items[11];
} Work;

extern Work *D_0042838C;
extern s32 get_audio_route_state(s32);

void func_0026D430(void)
{
    Item *item;

    D_0042838C->items[0].frame++;
    D_0042838C->items[1].frame++;
    D_0042838C->items[2].frame++;
    item = &D_0042838C->items[4];
    if (item->motion == 0) {
        item->frame++;
        D_0042838C->items[5].frame++;
        item = &D_0042838C->items[6];
        item->frame++;
        if (item->motion >= 0 && get_audio_route_state(1) == 3) {
            if (item->frame >= D_0042838C->table->motions[item->motion].length)
                item->motion = -1;
        } else if (get_audio_route_state(1) == 5) {
            item->motion = -1;
        }
    }
    D_0042838C->items[7].frame++;
    D_0042838C->items[8].frame++;
    item = &D_0042838C->items[9];
    item->frame++;
    item->frames[0]++;
    item->frames[1]++;
    item->frames[2]++;
    D_0042838C->items[3].frame++;
    D_0042838C->items[10].frame++;
}
