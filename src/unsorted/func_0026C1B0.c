#include "m2c_prelude.h"

typedef struct Work { void *a; void *b[2]; void *c[4]; void *d[4]; void *e[2]; void *f[2]; void *g; void *h; } Work;
extern void collect_render_node_graph();
void func_0026C1B0(Work *work)
{
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;

    if (work->a)
        collect_render_node_graph(work->a, 1);
    for (i = 0; i < 2; i++) {
        if (work->b[i])
            collect_render_node_graph(work->b[i], 1);
    }
    for (j = 0; j < 4; j++) {
        if (work->c[j])
            collect_render_node_graph(work->c[j], 1);
    }
    for (k = 0; k < 4; k++) {
        if (work->d[k])
            collect_render_node_graph(work->d[k], 1);
    }
    for (l = 0; l < 2; l++) {
        if (work->e[l])
            collect_render_node_graph(work->e[l], 1);
    }
    for (m = 0; m < 2; m++) {
        if (work->f[m])
            collect_render_node_graph(work->f[m], 1);
    }
    if (work->g)
        collect_render_node_graph(work->g, 1);
    if (work->h)
        collect_render_node_graph(work->h, 1);
}
