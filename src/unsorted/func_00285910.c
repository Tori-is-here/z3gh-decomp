#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Node {
    u8 unknown_00[0x20];
    f32 x;
    u8 unknown_24[0x2C];
    f32 red, green, blue, alpha;
} Node;
typedef struct Slide {
    s32 unknown_00;
    s32 unknown_04;
    Node *node;
    s16 unknown_0C;
    u16 flags;
    s32 unknown_10;
    f32 time;
} Slide;
typedef struct Fade { f32 value, target, step; } Fade;
extern Fade D_00543C70[];
extern f32 D_0042803C;
extern void append_render_queue_record(void *);
extern void func_00285900();
static inline void place_node(Node *node, s32 side, f32 time)
{
    f32 progress;
    f32 from;
    f32 to;

    if (side) {
        from = 560.0f;
        to = 840.0f;
    } else {
        from = 48.0f;
        to = -240.0f;
    }
    progress = time / 14.0f;
    node->x = from + progress * (to - from);
    node->alpha = 1.0f - progress;
}
static inline void update_fade(s16 side)
{
    if (!D_00543C70[side].step)
        return;
    D_00543C70[side].value += D_0042803C * D_00543C70[side].step;
    if (D_00543C70[side].step > 0.0f) {
        if (D_00543C70[side].value > D_00543C70[side].target) {
            D_00543C70[side].value = D_00543C70[side].target;
            D_00543C70[side].step = 0.0f;
        }
    } else if (D_00543C70[side].value < D_00543C70[side].target) {
        D_00543C70[side].value = D_00543C70[side].target;
        D_00543C70[side].step = 0.0f;
    }
}
void func_00285910(u8 *task)
{
    Slide *slide = (Slide *)(task + 0x30);
    Node *node = slide->node;
    s16 side;

    slide->time += D_0042803C;
    if (slide->time > 14.0f)
        slide->time = 14.0f;
    place_node(node, slide->flags & 1, slide->time);
    side = slide->flags & 1;
    node = slide->node;
    update_fade(side);
    node->red = node->green = node->blue = D_00543C70[side].value;
    append_render_queue_record(slide->node);
    if (slide->time < 14.0f)
        return;
    set_task_callback(task, func_00285900);
}
