#include "m2c_prelude.h"

typedef struct RenderNode RenderNode;
typedef struct {
    u8 prefix[0x14];
    const void **models;
    u32 reserved;
    const void **tracks;
} MenuGraph;
typedef struct {
    u8 prefix[16];
    MenuGraph *graph;
    u8 reserved[0x260];
    RenderNode *nodes[27];
} MenuState;
extern MenuState *g_mode_reset_word_00428500;
RenderNode *acquire_render_record_node(const void *, f32);
RenderNode *build_render_node_from_source(const void *, f32);

#define TRACK(dst, idx) menu->nodes[(dst - 0x274) / 4] = acquire_render_record_node(menu->graph->tracks[idx], 0.0f)
#define MODEL(dst, idx) menu->nodes[(dst - 0x274) / 4] = build_render_node_from_source(menu->graph->models[idx], 0.0f)

void func_002DF070(void)
{
    MenuState *menu = g_mode_reset_word_00428500;
    int i;
    int offset;
    u8 *dst;
    TRACK(0x284, 57);
    TRACK(0x298, 211);
    TRACK(0x29c, 277);
    TRACK(0x2a0, 275);
    TRACK(0x2a4, 273);
    TRACK(0x2a8, 271);
    MODEL(0x2ac, 23);
    MODEL(0x2b0, 24);
    MODEL(0x2b4, 18);
    TRACK(0x2b8, 281);
    MODEL(0x2bc, 20);
    MODEL(0x2c0, 26);
    MODEL(0x2c4, 27);
    TRACK(0x2c8, 324);
    TRACK(0x2cc, 317);
    TRACK(0x2d0, 322);
    TRACK(0x2d4, 316);
    MODEL(0x2d8, 19);
    TRACK(0x2dc, 299);
    for (i = 0; i < 4; ++i) {
        dst = ((u8 *)menu) + i * 4;
        offset = i * 4;
        *((RenderNode **)(dst + 0x2e0)) =
            acquire_render_record_node(((const void **)(((u8 *)menu->graph->tracks) + offset))[303], 0.0f);
    }

    TRACK(0x288, 119);
    TRACK(0x28c, 116);
    TRACK(0x290, 117);
    TRACK(0x294, 118);
}
