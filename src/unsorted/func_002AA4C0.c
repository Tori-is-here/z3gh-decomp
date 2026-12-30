#include "m2c_prelude.h"

typedef struct Slot { void *file; s8 *data; s32 *header; u8 *tables; s32 value; u8 *parts[8]; } Slot;
typedef struct Item { u8 unknown_00[0x28]; s16 width; u8 unknown_2A[4]; s16 enabled; u8 unknown_30[0x20]; } Item;
typedef struct Work { f32 position[4]; u8 unknown_10[0x130]; } Work;
typedef struct Screen { Item items[4]; u8 unknown_140[0x16]; s16 selected; u8 unknown_158[0x28]; } Screen;
extern Slot D_0055FA90[][2];
extern Screen D_0055FB60;
extern void release_file_work_reference(void *);
extern void *memset(void *, s32, u32);
void func_002AA4C0(s32 number, s32 side, void *file, s8 *data)
{
    Slot *slot;
    f32 *position;

    if (side < 0 || side >= 2)
        side = 0;
    slot = &D_0055FA90[number][side];
    if (slot->file) {
        release_file_work_reference(slot->file);
        slot->file = 0;
    }
    slot->file = file;
    slot->data = data;
    slot->header = (s32 *)(slot->data + slot->data[4]);
    slot->tables = (u8 *)(slot->data + slot->data[8]);
    slot->value = slot->header[0];
    slot->parts[0] = slot->tables;
    slot->parts[1] = slot->tables + 0x98;
    slot->parts[2] = slot->tables + 0x130;
    slot->parts[3] = slot->tables + 0x1C8;
    slot->parts[4] = slot->tables + 0x260;
    slot->parts[5] = slot->tables + 0x2F8;
    slot->parts[6] = slot->tables + 0x390;
    slot->parts[7] = slot->tables + 0x428;
    ((f32 *)&D_0055FB60)[0] = 0.0f;
    ((f32 *)&D_0055FB60)[1] = 0.0f;
    ((f32 *)&D_0055FB60)[2] = 0.0f;
    ((f32 *)&D_0055FB60)[3] = 1.0f;
    memset(&D_0055FB60, 0, 0x180);
    D_0055FB60.selected = -1;
    D_0055FB60.items[0].width = 8;
    D_0055FB60.items[0].enabled = 1;
    D_0055FB60.items[1].width = 8;
    D_0055FB60.items[1].enabled = 1;
    D_0055FB60.items[2].width = 8;
    D_0055FB60.items[2].enabled = 1;
    D_0055FB60.items[3].width = 8;
    D_0055FB60.items[3].enabled = 1;
}
