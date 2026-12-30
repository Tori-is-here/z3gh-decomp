#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct { u8 pad[0x10]; u8 *header; } DrawAssets;
typedef struct { RenderRecordNode *nodes[3]; s16 style, mode; } DrawState;
extern DrawAssets *D_0042854C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;
extern void flush_render_queue_records(void);
extern void func_00134600(s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void func_002FEE40(DrawState *, s32);

void func_002FF0A0(u8 *state)
{
    DrawState *draw = (DrawState *)state;
    DrawAssets *assets = D_0042854C;
    RenderRecordNode *node;
    u8 *header;
    flush_render_queue_records();
    func_00134600(0, 0);
    header = assets->header;
    D_004282F8 = header;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(header, 0x5000);
    D_00427EB8 = 0;
    node = draw->nodes[0];
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    node = draw->nodes[1];
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    node = draw->nodes[2];
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    flush_render_queue_records();
    if (draw->mode == 2) {
        s32 style;
        func_002FEE40(draw, draw->style);
        style = draw->style;
        switch (style) {
        case 4:

        case 6:
            return;
        }

        return;
    }
}
