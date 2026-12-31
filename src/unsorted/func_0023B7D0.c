#include "m2c_prelude.h"

typedef struct Record {
    f32 x, y, unknown_08, unknown_0C;
    f32 scale[4];
    u8 unknown_20[0x10];
    u32 flags;
    s16 number;
    u8 unknown_36[0xA];
} Record;

typedef struct Item {
    f32 time;
    u8 unknown_04[0xC];
    u8 *node;
    u8 unknown_14[0xC];
    s32 slot;
    s32 number;
} Item;

typedef struct Work {
    u8 unknown_0000[0x1114];
    u8 *resource;
    u8 unknown_1118[0x34];
    void *banks[2];
} Work;

extern Work *D_00427A04;
extern void collect_and_render_records_for_node(u8 *);
extern void sample_render_track_c_from_segment_chain(f32, void *, f32 *, s32);
extern void *memset(void *, s32, u32);
extern f32 func_00258A30(void *, Record *);

static inline void draw_item(Work *work, Item *item)
{
    Record record;
    f32 position[8];
    void *bank;

    bank = work->banks[item->slot];
    sample_render_track_c_from_segment_chain(0.0f, *(void **)(*(u8 **)(work->resource + 0x1C) + 0x23C),
                                             position, 0);
    memset(&record, 0, 0x40);
    record.x = position[0];
    record.y = position[1];
    record.scale[0] = 1.0f;
    record.scale[1] = 1.0f;
    record.scale[2] = 1.0f;
    record.scale[3] = 1.0f;
    record.flags |= 0x30001;
    record.number = item->number;
    func_00258A30(bank, &record);
}

void func_0023B7D0(Item *item)
{
    Work *work = D_00427A04;

    collect_and_render_records_for_node(item->node);
    if (item->time >= 8.0f)
        draw_item(work, item);
}
