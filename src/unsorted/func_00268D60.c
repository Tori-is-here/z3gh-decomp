#include "m2c_prelude.h"

typedef struct Screen { void *unknown_00[2]; void *nodes[9]; void *unknown_2C[2]; void *last; } Screen;
extern void collect_render_node_graph();
void func_00268D60(Screen *screen)
{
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
    if (screen->last)
        collect_render_node_graph(screen->last, 1);
}
