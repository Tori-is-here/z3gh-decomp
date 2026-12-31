#include "m2c_prelude.h"

typedef struct Node {
    f32 position[4];
    u8 unknown_10[0x50];
    f32 limit;
    f32 height;
    f32 width;
    f32 length;
    u8 unknown_70[0x10];
} Node;

typedef struct Link {
    Node *first, *second;
    f32 length;
} Link;

typedef struct Net {
    u8 unknown_00[0x48];
    f32 start, end;
    Link *links;
    Node *nodes;
    u8 unknown_58[4];
    s32 link_count;
    u8 unknown_60[0xC];
    s16 columns, rows;
} Net;

extern f32 distance_between_xyz_points(void *, void *);
extern f32 sinf(f32);

static inline Node *get_node(Net *net, s32 column, s32 row)
{
    return &net->nodes[column + net->columns * row];
}

/* Measures the links and rows of a net at rest. */
void func_001D2AE0(Net *net)
{
    Link *link;
    s32 count;
    s32 columns;
    s32 k;
    s32 row;
    s32 j;
    s32 i;
    s32 rows;
    f32 height;
    f32 step;
    f32 width;

    if (net == 0)
        return;
    link = net->links;
    count = net->link_count;
    do {
        link->length = distance_between_xyz_points(link->first, link->second);
    } while (--count);
    link = net->links;
    count = net->link_count;
    do {
        link->first->limit = 10000.0f;
        link->second->limit = 10000.0f;
    } while (--count);
    height = net->start;
    columns = net->columns;
    rows = net->rows;
    step = (net->end - net->start) / rows;
    for (i = 1; i < rows; i++) {
        width = 0.3f + 0.7f * sinf(3.1415927f * ((f32)i / (f32)rows));
        for (j = 0; j < columns; j++) {
            Node *node = get_node(net, j, i);

            node->height = height;
            node->width = width;
        }
        height += step;
    }
    count = columns;
    for (k = 0; k < count; k++) {
        Node *node = &net->nodes[k];

        node->length = 0.0f;
        for (row = 1; row < rows; row++) {
            Node *previous = node;

            node = get_node(net, k, row);
            node->length = distance_between_xyz_points(node, previous);
        }
    }
}
