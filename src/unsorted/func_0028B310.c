#include "m2c_prelude.h"

typedef struct Item { void *node; s32 unknown_04[2]; } Item;
typedef struct Screen { void *unknown_00[5]; void *nodes[12]; Item items[13]; } Screen;
extern void collect_render_node_graph();
void func_0028B310(Screen *screen)
{
    s32 i;

    if (screen->nodes[0])
        collect_render_node_graph(screen->nodes[0], 1);
    if (screen->nodes[1])
        collect_render_node_graph(screen->nodes[1], 1);
    if (screen->nodes[2])
        collect_render_node_graph(screen->nodes[2], 1);
    if (screen->nodes[3])
        collect_render_node_graph(screen->nodes[3], 1);
    if (screen->nodes[4])
        collect_render_node_graph(screen->nodes[4], 1);
    if (screen->nodes[5])
        collect_render_node_graph(screen->nodes[5], 1);
    if (screen->nodes[6])
        collect_render_node_graph(screen->nodes[6], 1);
    if (screen->nodes[7])
        collect_render_node_graph(screen->nodes[7], 1);
    if (screen->nodes[8])
        collect_render_node_graph(screen->nodes[8], 1);
    if (screen->nodes[9])
        collect_render_node_graph(screen->nodes[9], 1);
    if (screen->nodes[10])
        collect_render_node_graph(screen->nodes[10], 1);
    if (screen->nodes[11])
        collect_render_node_graph(screen->nodes[11], 1);
    for (i = 0; i < 13; i++) {
        Item *item = &screen->items[i];
        if (item->node) {
            collect_render_node_graph(item->node, 1);
            item->node = 0;
        }
    }
}
