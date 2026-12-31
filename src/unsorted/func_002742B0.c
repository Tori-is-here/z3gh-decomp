#include "m2c_prelude.h"
typedef struct Record {
    u64 character_mask;
    s16 unknown_08;
    u8 flags;
    u8 unknown_0B[0x1D];
} Record;
typedef struct Menu {
    u8 unknown_000[0x54];
    u8 *owned;
    s32 count;
    s32 first_item;
    s32 last_item;
    u8 unknown_064[0xD0];
    s16 items[596];
    s32 group_start[48];
    s32 kind_start[48];
} Menu;
extern Menu *D_0042839C;
extern Record D_00496120[];
void func_002742B0(void)
{
    u64 mask;
    s32 kind;
    u8 *owned;
    u8 *mark;
    s32 group;
    s32 count;
    Record *record;
    s32 item;

    owned = D_0042839C->owned;
    count = 0;
    for (group = 0; group < 0x2D; group++) {
        D_0042839C->group_start[group] = -1;
        mask = (u64)1 << group;
        for (mark = owned + 1, record = &D_00496120[1], item = 1; item < 0x253; item++, mark++, record++) {
            if (record->character_mask == mask && (record->flags & 3) == 0 && *mark != 0) {
                if (D_0042839C->group_start[group] == -1)
                    D_0042839C->group_start[group] = count;
                D_0042839C->items[count] = item;
                count++;
            }
        }
    }
    for (kind = 1; group < 0x30; kind++, group++) {
        D_0042839C->group_start[group] = -1;
        for (mark = owned + 1, record = &D_00496120[1], item = 1; item < 0x253; item++, mark++, record++) {
            if ((record->flags & 3) == kind && *mark > 0) {
                if (D_0042839C->group_start[group] == -1) {
                    D_0042839C->group_start[group] = count;
                    D_0042839C->kind_start[group] = count;
                }
                D_0042839C->items[count] = item;
                count++;
            }
        }
    }
    D_0042839C->last_item = D_0042839C->items[count - 1];
    D_0042839C->first_item = D_0042839C->items[0];
    D_0042839C->count = count;
}
