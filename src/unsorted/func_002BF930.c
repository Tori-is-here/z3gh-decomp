#include "m2c_prelude.h"

typedef struct Work { void *a; void *b[2]; void *c; void *d[12]; void *e[2]; void *f; void *g; void *h; s32 unknown_54; void *i; } Work;
extern void collect_render_node_graph();
void func_002BF930(Work *work)
{
    s32 i;
    s32 j;
    s32 k;

    if (work->a)
        collect_render_node_graph(work->a, 1);
    for (i = 0; i < 2; i++) {
        if (work->b[i])
            collect_render_node_graph(work->b[i], 1);
    }
    if (work->c)
        collect_render_node_graph(work->c, 1);
    for (j = 0; j < 12; j++) {
        if (work->d[j])
            collect_render_node_graph(work->d[j], 1);
    }
    for (k = 0; k < 2; k++) {
        if (work->e[k])
            collect_render_node_graph(work->e[k], 1);
    }
    if (work->f)
        collect_render_node_graph(work->f, 1);
    if (work->g)
        collect_render_node_graph(work->g, 1);
    if (work->h)
        collect_render_node_graph(work->h, 1);
    if (work->i)
        collect_render_node_graph(work->i, 1);
}
