#include "m2c_prelude.h"

void func_00283130(void);
void func_002831D0(void *);
void func_00318E60(void);
void func_00318F00(void *);
void collect_render_node_graph(void *, s32);
void release_file_request(void *, s32);
void release_pool_block(void *);
void retire_tcb_record(void *);
extern u8 *D_0042856C;
typedef struct Res {
    void *a;
    void *b;
} Res;
typedef struct Task {
    u8 pad[0x30];
    Res res;
} Task;
typedef struct Scene {
    void *p0;
    void *p4;
    Task *t8;
    Task *tC;
    u8 pad[4];
    void *n14;
} Scene;
typedef struct Holder {
    u8 pad[0x30];
    Scene *scene;
} Holder;
typedef struct Ctx {
    void *f0;
    void *f4;
    Holder *h8;
    void *tC;
    void *t10;
} Ctx;
void func_00315600(void)
{
    Scene **sp;
    Res *r;
    Task *t;
    Res *r2;
    Task *t2;
    Scene *s;
    Ctx *ctx;
    ctx = (Ctx *)D_0042856C;
    if (ctx != (void *)0) {
        sp = &ctx->h8->scene;
        s = *sp;
        t = s->t8;
        if (t != NULL) {
            r = &t->res;
            if (r->a != NULL) {
                func_002831D0(r->a);
            }
            if (r->b != NULL) {
                func_00318F00(r->b);
            }
            retire_tcb_record(t);
        }
        t2 = s->tC;
        if (t2 != NULL) {
            r2 = &t2->res;
            if (r2->a != NULL) {
                func_002831D0(r2->a);
            }
            if (r2->b != NULL) {
                func_00318F00(r2->b);
            }
            retire_tcb_record(t2);
        }
        func_00283130();
        func_00318E60();
        if ((*sp)->n14 != (void *)0) {
            collect_render_node_graph((*sp)->n14, 1);
        }
        if (s->p0 != (void *)0) {
            release_pool_block(s->p0);
        }
        if (s->p4 != (void *)0) {
            release_pool_block(s->p4);
        }
        release_pool_block(s);
        if (ctx->tC != (void *)0) {
            retire_tcb_record(ctx->tC);
        }
        if (ctx->t10 != (void *)0) {
            retire_tcb_record(ctx->t10);
        }
        retire_tcb_record(ctx->h8);
        if (ctx->f0 != (void *)0) {
            release_file_request(ctx->f0, 0);
        }
        if (ctx->f4 != (void *)0) {
            release_file_request(ctx->f4, 0);
        }
        release_pool_block(ctx);
        D_0042856C = (void *)0;
    }
}
