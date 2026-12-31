#include "m2c_prelude.h"
typedef struct Node Node;

typedef struct Key {
    u8 unknown_00[8];
} Key;

typedef struct Item {
    s16 shown;
    s8 kind;
    u8 unknown_03;
    Node *panel;
    Node *cursor;
    u8 unknown_0C[0x10];
} Item;

typedef struct Ring {
    u8 unknown_00[0xC];
    s8 count;
    u8 unknown_0D[3];
    s64 mask;
    u8 unknown_18[0x10];
    Item *first;
    Item items[39];
    Key keys[39];
} Ring;

typedef struct Task {
    u8 unknown_00[0x30];
    Ring *ring;
} Task;

extern void *memset(void *, s32, u32);
extern void collect_render_node_graph(Node *, s32);
extern void func_00303E90(Ring *), func_00303DB0(Ring *), func_00303C20(Ring *);
extern void func_00303410(Ring *, s16);

static inline void set_mask(Ring *ring, s64 mask)
{
    s32 i;

    ring->mask = mask;
    ring->count = 0;
    for (i = 0; i < 39; i++) {
        if (ring->mask & ((s64)1 << i))
            ring->count++;
    }
}

static inline void release_nodes(Ring *ring)
{
    Item *item;
    s32 i;

    for (i = 0; i < 39; i++) {
        item = &ring->items[i];
        if (item->panel != 0) {
            collect_render_node_graph(item->panel, 1);
            item->panel = 0;
        }
        if (item->cursor != 0) {
            collect_render_node_graph(item->cursor, 1);
            item->cursor = 0;
        }
    }
}

static inline void fill(Ring *ring)
{
    s16 next = 0;
    s32 i;

    for (i = 0; i < 39; i++) {
        if (ring->mask & ((s64)1 << i))
            ring->items[next++].kind = i;
    }
}

void func_00304180(Task *task, s64 mask)
{
    Ring *ring;
    s32 row = 0;

    if (task != 0) {
        ring = task->ring;
        if (ring->first != 0)
            row = ring->first->kind;
        set_mask(ring, mask);
        release_nodes(ring);
        ring->first = 0;
        memset(ring->items, 0, sizeof(ring->items));
        memset(ring->keys, 0, sizeof(ring->keys));
        func_00303E90(ring);
        fill(ring);
        ring->first = ring->items;
        func_00303DB0(ring);
        func_00303C20(ring);
        func_00303410(ring, row);
        func_00303DB0(ring);
    }
}
