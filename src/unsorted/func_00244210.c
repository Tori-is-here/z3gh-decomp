#include "m2c_prelude.h"
#include "render_node_graph.h"
#include "ordered_resource_record.h"
extern u8 D_00541CE0[0x640];
void set_record_word_0x38_to_minus_one(OrderedResourceRecord *);
typedef struct {
    void *unk_0;
    void *unk_4;
    void *unk_8;
    RenderRecordNode *unk_C;
    void *unk_10;
    s8 pad_14[0x38];
    void *unk_4C;
    s8 pad_50[0x4];
    OrderedResourceRecord *unk_54;
    OrderedResourceRecord *unk_58;
} S_front;

void func_00244210(void)
{
    S_front *front;
    u8 *back;
    s32 side;
    s32 i;
    s32 j;
    u8 *a;
    u8 *b;
    side = 0;
    a = D_00541CE0;
    b = a;
    do {
        front = (S_front *)(a + 0x210);
        back = b + 0x3A0;
        do {
            void *node = front->unk_0;
            if (node != 0)
                enqueue_render_graph_record(node, 1);
            front->unk_0 = 0;
        } while (0);
        do {
            void *node = front->unk_4;
            if (node != 0)
                enqueue_render_graph_record(node, 1);
            front->unk_4 = 0;
        } while (0);
        do {
            void *node = front->unk_8;
            if (node != 0)
                enqueue_render_graph_record(node, 1);
            front->unk_8 = 0;
        } while (0);
        do {
            void *node = front->unk_10;
            if (node != 0)
                enqueue_render_graph_record(node, 1);
            front->unk_10 = 0;
        } while (0);
        do {
            void *node = front->unk_4C;
            if (node != 0)
                enqueue_render_graph_record(node, 1);
            front->unk_4C = 0;
        } while (0);
        do {
            RenderRecordNode *node = front->unk_C;
            if (node != 0)
                collect_render_node_graph(node, 1);
            front->unk_C = 0;
        } while (0);
        {
            u8 *cursor;
            i = 0;
            cursor = back;
            do {
                do {
                    RenderRecordNode *node = *((RenderRecordNode **)(cursor + 0x30));
                    if (node != 0)
                        collect_render_node_graph(node, 1);
                    *((RenderRecordNode **)(cursor + 0x30)) = 0;
                } while (0);
                ++i;
                cursor += 4;
            } while (i < 8);
        }
        j = 0;
        do {
            do {
                void *node = *((void **)(back + 0x50));
                if (node != 0)
                    enqueue_render_graph_record(node, 1);
                *((void **)(back + 0x50)) = 0;
            } while (0);
            ++j;
            back += 4;
        } while (j < 6);
        do {
            RenderRecordNode *node = *((RenderRecordNode **)(a + 0x260));
            if (node != 0)
                collect_render_node_graph(node, 1);
            *((RenderRecordNode **)(a + 0x260)) = 0;
        } while (0);
        do {
            RenderRecordNode *node = *((RenderRecordNode **)(a + 0x26C));
            if (node != 0)
                collect_render_node_graph(node, 1);
            *((RenderRecordNode **)(a + 0x26C)) = 0;
        } while (0);
        do {
            RenderRecordNode *node = *((RenderRecordNode **)(a + 0x270));
            if (node != 0)
                collect_render_node_graph(node, 1);
            *((RenderRecordNode **)(a + 0x270)) = 0;
        } while (0);
        do {
            OrderedResourceRecord *node = front->unk_54;
            if (node != 0)
                set_record_word_0x38_to_minus_one(node);
            front->unk_54 = 0;
        } while (0);
        do {
            OrderedResourceRecord *node = front->unk_58;
            if (node != 0)
                set_record_word_0x38_to_minus_one(node);
            front->unk_58 = 0;
        } while (0);
        ++side;
        a += 0x64;
        b += 0x70;
    } while (side < 4);
}
