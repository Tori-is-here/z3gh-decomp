#include "m2c_prelude.h"

typedef struct Screen { void *unknown_00[3]; void *nodes[11]; void *record; } Screen;
extern void collect_render_node_graph();
extern void enqueue_render_graph_record();
void func_00283980(Screen *screen)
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
    if (screen->nodes[9])
        collect_render_node_graph(screen->nodes[9], 1);
    if (screen->nodes[10])
        collect_render_node_graph(screen->nodes[10], 1);
    if (screen->record)
        enqueue_render_graph_record(screen->record, 1);
}
