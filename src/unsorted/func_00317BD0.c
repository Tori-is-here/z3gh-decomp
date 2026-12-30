#include "m2c_prelude.h"

typedef struct { s32 pad0; void *root; void *nodes[3]; void *records[8]; } Graph;
extern void enqueue_render_graph_record(void *, s32);
extern void collect_render_node_graph(void *, s32);
void func_00317BD0(Graph *graph)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        if (graph->records[i] != 0) {
            enqueue_render_graph_record(graph->records[i], 1);
            graph->records[i] = 0;
        }
    }
    if (graph->root != 0) {
        collect_render_node_graph(graph->root, 1);
        graph->root = 0;
    }
    for (i = 0; i < 3; i++) {
        if (graph->nodes[i] != 0) {
            collect_render_node_graph(graph->nodes[i], 1);
            graph->nodes[i] = 0;
        }
    }
}
