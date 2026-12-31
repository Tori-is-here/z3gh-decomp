#include "m2c_prelude.h"

typedef struct Image {
    s32 data;
    s32 flags;
    s32 format;
    s32 unknown_0C;
    s16 width;
    s16 height;
    s32 unknown_14;
    s32 size;
    s32 clut;
    s32 unknown_20;
    s32 clut_data;
    s32 clut_size;
} Image;

typedef struct Record {
    Image *image;
    s32 data;
    u8 *context;
    s16 block;
    s16 block_count;
    u8 unknown_10[0xC];
    s32 flags;
    s16 clut_block;
    s8 clut_count;
    s8 clut_kind;
    s32 clut_data;
    u8 unknown_28[0x18];
} Record;

typedef struct Context {
    s8 kind;
    u8 unknown_01;
    s16 used;
    s16 capacity;
    s16 start;
    s16 limit;
    s16 next;
    s16 clut_start;
    s16 clut_limit;
    s16 clut_next;
    s16 oldest;
    s16 newest;
    s16 unknown_16;
    u8 unknown_18[0xC];
    Record *records;
    u8 *contexts;
} Context;

extern s32 D_00428010, D_00428018;

static inline s32 round(s32 a, s32 b)
{
    return a + b - 1;
}

extern s32 D_00416C00[];
extern s32 D_00416C20[];
extern void initialize_render_resource_context_storage(Context *, Record *);

Record *allocate_render_resource_record(Context *context, Image *image, s32 clut_kind)
{
    Record *record;
    s32 index;
    Record *entry;
    s32 start;
    s32 blocks;
    s32 end;
    s32 mask;
    s32 count;

    end = (image->flags >> 2) & 3;
    record = &context->records[context->newest];
    if (context->kind != 1)
        record->context = context->contexts + context->newest * 0x2D0;
    else
        record->context = 0;
    mask = context->capacity - 1;
    context->newest = (context->newest + 1) & mask;
    context->used++;
    record->image = image;
    record->flags = image->flags;
    record->data = image->data + D_00428018;
    if (end != 0) {
        count = image->size;
        if (image->format == 1)
            count = (count << 2) / 3;
        count = (count + 0xFF) & ~0xFF;
        blocks = (count + 0xFF) >> 8;
        count >>= 2;
        while (end > 0) {
            blocks += (count + 0xFF) >> 8;
            count >>= 2;
            end--;
        }
        blocks = (blocks + 0x1F) & ~0x1F;
    } else {
        if ((image->format & 7) < 3)
            count = (image->width + 0x3F) >> 6;
        else
            count = (image->width + 0x7F) >> 7;
        blocks = (round(image->height, D_00416C00[image->format & 7])) >> D_00416C20[image->format & 7];
        blocks = (count * blocks) << 5;
    }
    record->block_count = blocks;
    start = context->next;
    end = start + blocks;
    entry = &context->records[context->oldest];
    if (context->used > 1) {
        if (context->limit < end) {
            start = context->start;
            end = start + blocks;
            index = context->oldest;
            count = context->used;
            while (entry->block != start) {
                index = (index + 1) & mask;
                entry++;
                if (index == 0)
                    entry = context->records;
                count--;
                if (count == 1) {
                    index = mask & (mask + context->newest);
                    start = context->start;
                    end = start + blocks;
                    context->used = count;
                    context->oldest = index;
                    context->unknown_16 = index;
                    goto done;
                }
            }
            goto release;
        } else if (entry->block < end && start < entry->block + entry->block_count) {
            index = context->oldest;
            count = context->used;
        release:
            do {
                index = (index + 1) & mask;
                entry++;
                if (index == 0)
                    entry = context->records;
                count--;
                if (count == 1) {
                    index = mask & (mask + context->newest);
                    start = context->start;
                    end = start + blocks;
                    break;
                }
            } while (entry->block < end && start < entry->block + entry->block_count);
            context->used = count;
            context->oldest = index;
            context->unknown_16 = index;
        }
    }
done:
    context->next = end;
    record->block = start;
    if (image->clut != 0) {
        record->clut_kind = clut_kind;
        record->clut_count = (image->clut_size + 0xFF) >> 8;
        record->clut_data = D_00428010 + image->clut_data;
        if (context->clut_next + record->clut_count > context->clut_limit)
            context->clut_next = context->clut_start;
        record->clut_block = context->clut_next;
        context->clut_next += record->clut_count;
        if (context->clut_next >= context->clut_limit)
            context->clut_next = context->clut_start;
    } else {
        record->clut_kind = -1;
        record->clut_count = 0;
        record->clut_data = 0;
        record->clut_block = 0;
    }
    initialize_render_resource_context_storage(context, record);
    return record;
}
