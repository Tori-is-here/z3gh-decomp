#include "m2c_prelude.h"
typedef struct Player Player;

typedef struct PlayerTable {
    u8 unknown_00[0x18];
    void (*set_path)(Player *, char *);
    u8 unknown_1C[4];
    s32 (*get_state)(Player *);
} PlayerTable;

struct Player {
    PlayerTable *table;
};

typedef struct Frame {
    void *data;
    s32 kind;
    s32 width;
    s32 height;
    s32 rows;
    s32 row_size;
    u8 unknown_18[0x34];
} Frame;

typedef struct Slot {
    Player *player;
    s32 work;
    void *image;
    u8 unknown_0C[8];
    s8 flags;
    u8 unknown_15[3];
    s32 track;
    s32 repeats;
    s32 width;
    s32 height;
    s32 texture_width;
    s32 texture_height;
    u8 unknown_30[0x10];
    Frame frame;
    char path[0x84];
} Slot;

extern volatile Slot sofdec_playback_slots[];
extern void func_00184C10(Player *, Frame *);
extern s32 func_001894A0(Player *);
extern void func_0018C4C0(Player *, Frame *, void *);
extern void FlushCache_0010A4E0(s32);
extern void func_0012FA80(void *, void *, s32);
extern void func_00185518(Player *);
extern void func_00186C20(Player *, s32, s32);
extern void func_0018A638(Player *, char *);
extern void func_0018A858(Player *, s32, s32);

void update_primary_sofdec_playback_slot(void)
{
    s32 i;
    s32 count;
    s32 size;
    Slot *slot;
    u8 *from;
    u8 *to;
    for (i = 0, slot = (Slot *)sofdec_playback_slots; i <= 0; i++, slot++) {
        if (slot->player == 0)
            continue;
        if (slot->image != 0) {
            func_00184C10(slot->player, &slot->frame);
            if (slot->frame.data != 0) {
                slot->width = slot->frame.width;
                slot->height = slot->frame.height;
                slot->texture_width = slot->width;
                if (slot->frame.kind == 1) {
                    switch (func_001894A0(slot->player)) {
                    case 0x21:
                        slot->texture_height = slot->height >> 1;
                        func_0018C4C0(slot->player, &slot->frame, slot->frame.data);
                        FlushCache_0010A4E0(0);
                        from = slot->frame.data;
                        to = slot->image;
                        size = slot->frame.row_size << 10;
                        for (count = slot->frame.rows; count > 0; count--) {
                            func_0012FA80(to, from, size >> 5);
                            from += size;
                            to += size >> 1;
                        }
                        break;
                    case 0x41:
                    case 0x31:
                        slot->texture_height = slot->height;
                        func_0018C4C0(slot->player, &slot->frame, slot->image);
                        FlushCache_0010A4E0(0);
                        break;
                    case 0x101:
                        slot->texture_height = slot->height >> 1;
                        break;
                    default:
                        slot->texture_height = slot->height;
                        func_0018C4C0(slot->player, &slot->frame, slot->image);
                        FlushCache_0010A4E0(0);
                        break;
                    }
                } else {
                    switch (func_001894A0(slot->player)) {
                    case 0x21:
                        slot->texture_height = slot->height >> 1;
                        func_0018C4C0(slot->player, &slot->frame, slot->frame.data);
                        FlushCache_0010A4E0(0);
                        from = slot->frame.data;
                        to = slot->image;
                        size = slot->frame.row_size << 10;
                        for (count = slot->frame.rows; count > 0; count--) {
                            func_0012FA80(to, from, size >> 5);
                            from += size;
                            to += size >> 1;
                        }
                        break;
                    default:
                        slot->texture_height = slot->height;
                        func_0012FA80(slot->image, slot->frame.data,
                                      slot->texture_width * slot->texture_height * 4 >> 4);
                        break;
                    }
                }
                func_00185518(slot->player);
                slot->flags |= 2;
            }
        }
        if (slot->player->table->get_state(slot->player) == 3 && slot->repeats != 0) {
            if (slot->repeats != -1) {
                if (slot->track == -1)
                    slot->player->table->set_path(slot->player, (char *)slot->path);
                else
                    func_00186C20(slot->player, slot->track >> 16, slot->track & 0xFFFF);
                slot->repeats--;
            } else {
                if (slot->track == -1)
                    func_0018A638(slot->player, slot->path);
                else
                    func_0018A858(slot->player, slot->track >> 16, slot->track & 0xFFFF);
            }
        }
    }
}
