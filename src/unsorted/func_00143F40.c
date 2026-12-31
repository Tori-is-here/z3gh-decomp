#include "m2c_prelude.h"

typedef struct Player Player;

typedef struct Frame {
    void *data;
    s32 kind;
    s32 width, height, rows, row_size;
    u8 unknown_18[0x34];
} Frame;

typedef struct Slot {
    Player *player;
    s32 work;
    void *image;
    s32 base;
    u32 blend;
    s8 flags;
    u8 unknown_15[3];
    s32 track, repeats;
    s32 width, height;
    s32 texture_width, texture_height;
    f32 full_width, full_height;
    s64 clamp;
    Frame frame;
    char path[0x84];
} Slot;

typedef struct StartPacket {
    u64 dma_tag;
    u32 flush, direct;
} StartPacket;

typedef struct UploadPacket {
    u32 dma_tag, unknown_04, unknown_08, unknown_0C;
    u64 gif_tag, gif_registers;
    s16 source_base, source_width, destination_base, destination_width;
    u64 transfer_register;
    s32 width, height;
    u64 size_register;
} UploadPacket;

typedef struct BlockPacket {
    u32 dma_tag, unknown_04, unknown_08, unknown_0C;
    u64 gif_tag, gif_registers;
    s16 source_x, source_y, x, y;
    u64 position_register;
    s32 direction, unknown_34;
    u64 direction_register, image_tag, unknown_48;
    u32 data_tag, data_address, unknown_58, unknown_5C;
} BlockPacket;

typedef struct TexturePacket {
    u32 dma_tag, unknown_04, unknown_08, unknown_0C;
    u64 gif_tag, gif_registers;
    u64 flush, flush_register;
    u64 filter, filter_register;
    s32 texture[2];
    u64 texture_register;
} TexturePacket;

extern Slot sofdec_playback_slots[];
extern u8 *D_00427EA8;
extern const char D_00416B70[];
extern void func_00184C10(Player *, Frame *);
extern s32 func_001894A0(Player *);
extern void func_0018C4C0(Player *, Frame *, void *);
extern void FlushCache_0010A4E0(s32);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern void func_001305F0(void);
extern void func_00185518(Player *);

/* Uploads the current film frame as a texture. Returns 0 while there is none and 1 after an upload. */
s32 func_00143F40(s32 number)
{
    s32 result = 2;
    s32 is_converted = 0;
    void *buffer = NULL;
    Slot *slot = &sofdec_playback_slots[number];
    u8 *image;
    u8 *packet;
    u8 *upload;
    u8 *start;
    s32 columns, rows, skip, x, y, log_width, log_height;
    u32 data;

    if (slot->player == NULL)
        return -1;
    if (slot->image == NULL) {
        func_00184C10(slot->player, &slot->frame);
        if (slot->frame.data != NULL)
            slot->flags |= 2;
    }
    packet = D_00427EA8;
    ((StartPacket *)packet)->dma_tag = 0;
    ((StartPacket *)packet)->flush = 0x11000000;
    ((StartPacket *)packet)->direct = 0x13000000;
    start = packet;
    packet += sizeof(StartPacket);
    upload = packet;
    if (!(slot->flags & 2)) {
        if (!slot->flags)
            return 0;
        if (!(slot->flags & 1))
            return 0;
        image = slot->image;
        if (image == NULL)
            goto select;
    } else {
        image = slot->image;
        if (image == NULL) {
            image = slot->frame.data;
            if (slot->frame.kind != 2 || func_001894A0(slot->player) != 0x11)
                is_converted = 1;
        }
    }
    slot->width = slot->frame.width;
    slot->height = slot->frame.height;
    slot->texture_width = slot->width;
    columns = slot->frame.rows;
    skip = 0;
    switch (func_001894A0(slot->player)) {
    case 0x21:
        slot->texture_height = slot->height >> 1;
        rows = slot->frame.row_size >> 1;
        if (is_converted) {
            func_0018C4C0(slot->player, &slot->frame, slot->frame.data);
            FlushCache_0010A4E0(0);
            skip = rows << 10;
        }
        break;
    case 0x41:
    case 0x31:
    case 0x11:
        slot->texture_height = slot->height;
        rows = slot->frame.row_size;
        if (is_converted) {
            buffer = allocate_pool_block(slot->texture_width * slot->texture_height * 4, 0, D_00416B70, 862);
            if (buffer != NULL)
                image = buffer;
            func_0018C4C0(slot->player, &slot->frame, image);
            FlushCache_0010A4E0(0);
        }
        break;
    case 0x101:
        slot->texture_height = slot->height >> 1;
        rows = slot->frame.row_size >> 1;
        break;
    default:
        slot->texture_height = slot->height;
        rows = slot->frame.row_size;
        break;
    }
    ((UploadPacket *)packet)->dma_tag = 0x10000003;
    ((UploadPacket *)packet)->gif_tag = 0x1000000000000002;
    ((UploadPacket *)packet)->gif_registers = 0xE;
    ((UploadPacket *)packet)->source_base = 0;
    ((UploadPacket *)packet)->source_width = (slot->texture_width + 0x3F) >> 6;
    ((UploadPacket *)packet)->destination_base = slot->base;
    ((UploadPacket *)packet)->destination_width = (slot->texture_width + 0x3F) >> 6;
    ((UploadPacket *)packet)->transfer_register = 0x50;
    ((UploadPacket *)packet)->width = 16;
    ((UploadPacket *)packet)->height = 16;
    ((UploadPacket *)packet)->size_register = 0x52;
    packet += sizeof(UploadPacket);
    data = (u32)image & 0x0FFFFFFF;
    for (x = 0; x < columns; x++) {
        for (y = 0; y < rows; y++) {
            ((BlockPacket *)packet)->dma_tag = 0x10000004;
            ((BlockPacket *)packet)->gif_tag = 0x1000000000000002;
            ((BlockPacket *)packet)->gif_registers = 0xE;
            ((BlockPacket *)packet)->x = x << 4;
            ((BlockPacket *)packet)->y = y << 4;
            ((BlockPacket *)packet)->position_register = 0x51;
            ((BlockPacket *)packet)->direction = 0;
            ((BlockPacket *)packet)->direction_register = 0x53;
            ((BlockPacket *)packet)->image_tag = 0x0800000000000040;
            ((BlockPacket *)packet)->data_tag = 0x30000040;
            ((BlockPacket *)packet)->data_address = data;
            packet += sizeof(BlockPacket);
            data += 0x400;
        }
        data += skip;
    }
    slot->flags = 1;
    result = 1;
select:
    ((TexturePacket *)packet)->dma_tag = 0x60000004;
    ((TexturePacket *)packet)->gif_tag = 0x1000000000008003;
    ((TexturePacket *)packet)->gif_registers = 0xE;
    ((TexturePacket *)packet)->flush_register = 0x3F;
    ((TexturePacket *)packet)->filter = slot->blend;
    ((TexturePacket *)packet)->filter_register = 0x14;
    x = (slot->texture_width - 1) >> 4;
    log_width = 4;
    while (x != 0) {
        log_width++;
        x >>= 1;
    }
    slot->full_width = 1 << log_width;
    y = (slot->texture_height - 1) >> 4;
    log_height = 4;
    while (y != 0) {
        log_height++;
        y >>= 1;
    }
    slot->full_height = 1 << log_height;
    ((TexturePacket *)packet)->texture[0] =
        ((log_height & 3) << 30) |
        ((log_width << 26) | (slot->base | (((slot->texture_width + 0x3F) >> 6) << 14)));
    ((TexturePacket *)packet)->texture[1] = (log_height >> 2) | 4;
    ((TexturePacket *)packet)->texture_register = 6;
    packet += sizeof(TexturePacket);
    D_00427EA8 = packet;
    slot->clamp = ((s64)(slot->texture_width - 1) << 14) | ((s64)(slot->texture_height - 1) << 34) | 0xA;
    enqueue_dma_transfer(0, 1, 1, 0, 0, (u32)start & 0x0FFFFFFF, 1, 0);
    enqueue_dma_transfer(0, 2, 1, 1, (u32)upload & 0x0FFFFFFF, 0, 0, 0);
    if (slot->image == NULL) {
        if (slot->frame.data != NULL) {
            func_001305F0();
            func_00185518(slot->player);
        }
        if (buffer != NULL)
            release_pool_block(buffer);
    }
    return result;
}
