#include "m2c_prelude.h"

typedef struct Work { u8 unknown_00[0x10]; void *a; void *b[12]; void *c, *d, *e, *f, *g, *h; void *i[7]; void *j, *k; void *l[2]; void *m; void *block; } Work;
extern void collect_render_node_graph(void *, s32);
extern void release_pool_block(void *);
static inline void collect(void *node)
{
    if (node)
        collect_render_node_graph(node, 1);
}
void func_0026A390(Work *work)
{
    s32 i;
    s32 j;
    s32 k;

    collect(work->a);
    for (i = 0; i < 12; i++)
        collect(work->b[i]);
    collect(work->c);
    collect(work->d);
    collect(work->e);
    collect(work->f);
    collect(work->g);
    collect(work->h);
    for (j = 0; j < 7; j++)
        collect(work->i[j]);
    collect(work->j);
    collect(work->k);
    for (k = 0; k < 2; k++)
        collect(work->l[k]);
    collect(work->m);
    if (work->block)
        release_pool_block(work->block);
}
