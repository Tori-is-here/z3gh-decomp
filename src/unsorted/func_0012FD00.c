#include "m2c_prelude.h"
#include <stddef.h>

typedef struct TransformResource TransformResource;
typedef struct QuadBlock {
    s128 row[4];
} QuadBlock;
typedef struct { f32 x,y; } RenderPair;
typedef struct { f32 x,y,z; } RenderTriple;
typedef struct RenderQueuedItem {
    u32 reserved_00;
    u8 *resource_header;
    s32 resource_selector;
    TransformResource *body;
    u32 reserved_10;
    u32 flag_mask;
    u32 flag_insert;
    u32 mode;
    f32 depth;
    f32 render_scalars[5];
    s32 render_words[3];
    u8 reserved_44[8];
    s32 format_words[2];
    u32 reserved_54;
    s64 format_table[2];
    u8 reserved_68[8];
    s128 color;
    RenderPair vector_xy;
    s64 vector_zw;
    QuadBlock blocks[7];
    s32 extra_mode;
    RenderTriple extra_vector;
} RenderQueuedItem;
typedef struct RenderQueuedEntry {
    s32 order;
    RenderQueuedItem *item;
} RenderQueuedEntry;
typedef union {
    u32 words[4];
    s128 quad;
} DmaTag;

typedef char check_queue_entry[(sizeof(RenderQueuedEntry) == 8) ? 1 : -1];
typedef char check_item_blocks[(offsetof(RenderQueuedItem, blocks) == 0x90 &&
                               offsetof(RenderQueuedItem, extra_mode) == 0x250 &&
                               sizeof(RenderQueuedItem) == 0x260) ? 1 : -1];

extern void set_resource_translation_context(u8 *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern s32 build_transform_resource_packets(TransformResource *, u32, u32);
extern s32 enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);

/* Native fallback ignores its incoming item; shared one-GPR callback ABI. */
extern void func_001305E0(RenderQueuedItem *);
extern void (*D_00434730[])(void), (*D_00434734[])(void);
extern void (*D_0043473C[])(RenderQueuedItem *);

extern u8 *D_00428010, *D_00427EA8;
extern s32 D_00428018, D_00427EB0;
extern RenderQueuedEntry *D_00427EB4;
extern s32 g_mode_render_context_reset_word_00427EB8, D_00427EC8, D_00427EDC, D_00427EE0, D_00427EE4, D_00427EE8;
extern u32 D_00427ED4;
extern f32 D_00427924, D_00427928, D_0042792C, D_00427930, D_00427ED8;
extern s32 D_00427918, D_0042791C;
extern s64 D_003A6BC0[];
extern s64 D_003A6BC8[];
extern s64 D_00412488[];
extern s128 D_003A6BE0;
typedef union {
    f32 components[2];
    RenderPair pair;
    s64 packed;
} RenderVectorHead;
extern RenderVectorHead D_00412480[];
extern QuadBlock D_00412490, D_004124D0, D_00412510, D_00412550;
extern QuadBlock D_00412590, D_004125D0, D_00412610;
extern s32 D_00412650[];
extern RenderTriple D_00412654[];
extern const u8 D_00413160[];

void func_0012FD00(void)
{
    RenderQueuedEntry *entry;
    RenderQueuedItem *item;
    u32 first_packet;
    DmaTag *last_link;
    s32 remaining;
    void (*update_item)(RenderQueuedItem *);
    first_packet = 0;
    remaining = D_00427EB0;

    if (remaining != 0) {
        u8 *saved_header;
        s32 saved_selector;
        u32 saved_depth;
        s32 saved_mode, saved_word5c, saved_context, saved_word60, saved_word64;
        s32 saved_format0, saved_format1;
        f32 saved_scalar0, saved_scalar1, saved_scalar2, saved_scalar3, saved_scalar4;
        s64 saved_table0, saved_table1;
        struct {
            s128 color;
            RenderVectorHead vector_xy;
            s64 vector_zw;
            QuadBlock blocks[7];
            s32 mode;
            RenderTriple vector;
        } saved;


        {
            s32 sort_remaining;
            s32 count;
            s32 original_order;
            s32 best_order;
            s32 key;
            RenderQueuedEntry *sort_entry;
            RenderQueuedEntry *best;
            RenderQueuedItem *original_item;
            RenderQueuedEntry *probe;
            sort_remaining = remaining - 1;
            sort_entry = D_00427EB4;
            while (sort_remaining != 0) {
                original_order = sort_entry->order;
                original_item = sort_entry->item;
                best = sort_entry;
                best_order = original_order;
                probe = sort_entry + 1;
                count = sort_remaining;
                --sort_remaining;
                do {
                    --count;
                    key = probe->order;
                    if (best_order < key) {
                        best = probe;
                        best_order = key;
                    }
                    ++probe;
                } while (count != 0);
                sort_entry->order = best_order;
                sort_entry->item = best->item;
                best->order = original_order;
                best->item = original_item;
                ++sort_entry;
            }
        }

        saved_header = D_00428010;
        saved_selector = D_00428018;
        saved_mode = D_00427EE8;
        saved_context = g_mode_render_context_reset_word_00427EB8;
        saved_depth = D_00427ED4;
        saved_scalar0 = D_00427924;
        saved_scalar1 = D_00427928;
        saved_scalar2 = D_0042792C;
        saved_scalar3 = D_00427ED8;
        saved_scalar4 = D_00427930;
        saved_word5c = D_00427EDC;
        saved_word60 = D_00427EE0;
        saved_word64 = D_00427EE4;
        saved_format0 = D_00427918;
        saved_format1 = D_0042791C;
        {
            const s128 *active_color = &D_003A6BE0;
            s128 *backup_color = &saved.color;
            *backup_color = *active_color;
        }
        saved_table0 = D_003A6BC0[0];
        saved_table1 = D_003A6BC8[0];
        saved.vector_xy = D_00412480[0];
        saved.vector_zw = D_00412488[0];
        saved.blocks[0] = D_00412490;
        saved.blocks[1] = D_004124D0;
        saved.blocks[2] = D_00412510;
        saved.blocks[3] = D_00412550;
        saved.blocks[4] = D_00412590;
        saved.blocks[5] = D_004125D0;
        saved.blocks[6] = D_00412610;
        saved.mode = D_00412650[0];
        saved.vector = D_00412654[0];

        {
            void (*start)(void) = D_00434730[0];
            if (start != 0) start();
        }
        queue_zbuf_register_update(2, 1);
        update_item = D_0043473C[0];
        if (update_item == 0) update_item = func_001305E0;
        entry = D_00427EB4;

        do {
            item = entry->item;
            ++entry;
            if (item->resource_header != 0) {
                set_resource_translation_context(item->resource_header, item->resource_selector);
            }
            D_00427EE8 = item->mode & 1;
            g_mode_render_context_reset_word_00427EB8 = (item->mode >> 1) & 1;
            D_00427ED4 = (u32)item->depth;
            D_00427924 = item->render_scalars[0];
            D_00427928 = item->render_scalars[1];
            D_0042792C = item->render_scalars[2];
            D_00427ED8 = item->render_scalars[3];
            D_00427930 = item->render_scalars[4];
            D_00427EDC = item->render_words[0];
            D_00427EE0 = item->render_words[1];
            D_00427EE4 = item->render_words[2];
            D_00427918 = item->format_words[0];
            D_0042791C = item->format_words[1];
            {
                s128 *active_color = &D_003A6BE0;
                *active_color = item->color;
            }
            D_003A6BC0[0] = item->format_table[0];
            D_003A6BC8[0] = item->format_table[1];
            D_00412480[0].pair = item->vector_xy;
            D_00412488[0] = item->vector_zw;
            D_00412490 = item->blocks[0];
            D_004124D0 = item->blocks[1];
            D_00412510 = item->blocks[2];
            D_00412550 = item->blocks[3];
            D_00412590 = item->blocks[4];
            D_004125D0 = item->blocks[5];
            D_00412610 = item->blocks[6];
            D_00412650[0] = item->extra_mode;
            D_00412654[0] = item->extra_vector;
            D_00427EC8 = -1;

            update_item(item);

            --remaining;
            if (first_packet != 0) {
                last_link->words[1] = (u32)build_transform_resource_packets(
                    item->body, item->flag_mask, item->flag_insert);
            } else {
                first_packet = (u32)build_transform_resource_packets(
                    item->body, item->flag_mask, item->flag_insert);
            }
            last_link = (DmaTag *)(D_00427EA8 - 0x10);
        } while (remaining != 0);

        last_link->words[0] = 0x60000000u;
        enqueue_dma_transfer(0, 1, 1, 1, first_packet & 0x0FFFFFFFu, 0, 0, 0);
        queue_zbuf_register_update(2, 0);

        set_resource_translation_context(saved_header, saved_selector);
        D_00427EE8 = saved_mode;
        g_mode_render_context_reset_word_00427EB8 = saved_context;
        D_00427ED4 = saved_depth;
        D_00427924 = saved_scalar0;
        D_00427928 = saved_scalar1;
        D_0042792C = saved_scalar2;
        D_00427ED8 = saved_scalar3;
        D_00427930 = saved_scalar4;
        D_00427EDC = saved_word5c;
        D_00427EE0 = saved_word60;
        D_00427EE4 = saved_word64;
        D_00427918 = saved_format0;
        D_0042791C = saved_format1;
        {
            const s128 *backup_color = &saved.color;
            s128 *active_color = &D_003A6BE0;
            *active_color = *backup_color;
        }
        D_003A6BC0[0] = saved_table0;
        D_003A6BC8[0] = saved_table1;
        D_00412480[0] = saved.vector_xy;
        D_00412488[0] = saved.vector_zw;
        D_00412490 = saved.blocks[0];
        D_004124D0 = saved.blocks[1];
        D_00412510 = saved.blocks[2];
        D_00412550 = saved.blocks[3];
        D_00412590 = saved.blocks[4];
        D_004125D0 = saved.blocks[5];
        D_00412610 = saved.blocks[6];
        D_00412650[0] = saved.mode;
        D_00412654[0] = saved.vector;
        {
            void (*finish)(void) = D_00434734[0];
            if (finish != 0) finish();
        }
        D_00427EB0 = 0;
    }
    { u32 queue=0, channel=1, direction=1, mode=1; const u8 *tag=D_00413160; enqueue_dma_transfer(queue,channel,direction,mode,(u32)tag,0,0,0); }
}
