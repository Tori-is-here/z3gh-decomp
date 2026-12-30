#include "m2c_prelude.h"

void func_00145040(s32, s32, s32, s32);
void func_00145200(s32, s32, f32);
s32 build_render_node_from_source(s32, f32);
void dispatch_registered_resource_format(s32);
void release_file_request(void *, s32);
void relocate_resource_graph(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_0042858C;
extern f32 D_004960D0[];
extern void func_0031BF90();

typedef struct {
  u8 *a;
  u8 *b;
  s32 c;
  s32 d;
} Ctx;

typedef struct {
  u8 pad[0x1C];
  s32 cb;
} Obj;

void func_0031C0E0(u8 *arg0)
{
    u8 *node;
    Ctx *ctx;
    s32 d;
    ctx = (Ctx *)g_mode_reset_word_0042858C;
    node = *((u8 **)(arg0 + 0x30));
    if (((void *)ctx->d) == 0) {
        if (*((s16 *)(ctx->b + 4)) != 3) {
            return;
        }
        ctx->c = *((s32 *)(ctx->a + 0x54));
        *((s32 *)(ctx->a + 0x54)) = 0;
        release_file_request(ctx->a, 0);
        ctx->a = 0;
        ctx->d = *((s32 *)(ctx->b + 0x54));
        *((s32 *)(ctx->b + 0x54)) = 0;
        release_file_request(ctx->b, 0);
        ctx->b = 0;
        relocate_resource_graph(ctx->c);
        dispatch_registered_resource_format(ctx->d);
    }
    ctx = (Ctx *)g_mode_reset_word_0042858C;
    d = ctx->d;
    D_004282F8 = d;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(d, 0x6000);
    D_00427EB8 = 0;
    *((s32 *)node) = build_render_node_from_source(*(*((s32 **)(ctx->c + 0x14))), 0.0f);
    node[0xF] = 2;
    *((s32 *)(node + 0x14)) = 0x41F00000;
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f)) {
        func_00145040(0, 0, 0x15, 0);
    }
end:;

    ((Obj *)arg0)->cb = (func_0031BF90 == 0) ? (0) : ((s32)func_0031BF90);
}
