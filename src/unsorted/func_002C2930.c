#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct Node {
    u8 unknown_00[4];
    struct Holder *holder;
    u8 unknown_08[0x10];
    struct Node *children[2];
} Node;
typedef struct Holder {
    u8 unknown_00[0x1C];
    void *data;
} Holder;
typedef struct Mode {
    u8 unknown_00[0x154];
    Holder *layout;
    u8 *resource;
} Mode;
extern Mode *g_mode_reset_word_004284DC;
extern s32 D_004C71AC[];
extern s32 D_004C71B0[];
extern s32 update_render_state_token_pair(s32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void set_resource_translation_context(u8 *, s32);
extern void func_00137930(s32, void *, s32, s32, s32);
extern void append_vu_render_record(Vector *, Vector *);
extern void flush_render_packet_batch(void);
static inline s32 get_picture_number(s32 number)
{
    return number + 0x1B;
}

void func_002C2930(void)
{
    Vector position;
    Vector coordinate;
    f32 width;
    s32 number = D_004C71AC[0];
    s32 saved = update_render_state_token_pair(0, 0x3040A);
    f32 height;
    u8 *resource;
    queue_zbuf_register_update(2, 1);
    vu_copy(&position, ((Node *)g_mode_reset_word_004284DC->layout->data)->children[0]->holder->data);
    resource = g_mode_reset_word_004284DC->resource;
    width = *(s16 *)(((s32 *)(*(s32 *)(resource + 0x14) +
                              (s32)resource))[get_picture_number(number) - *(s32 *)(resource + 0x18)] +
                     resource + 0x10);
    height =
        *(s16 *)(resource + 0x12 +
                 ((s32 *)(*(s32 *)(resource + 0x14) + resource))[number + 0x1B - *(s32 *)(resource + 0x18)]);
    set_resource_translation_context(resource, 0x600000);
    func_00137930(0x40000C24, 0, number + 0x1B, 0x44, 5);
    position.x -= width * 0.5f * 0.8f;
    position.y -= height * 0.5f * 0.8f;
    position.z -= 10.0f;
    coordinate.x = 0.0f;
    coordinate.z = 1.0f;
    coordinate.w = 1.0f;
    coordinate.y = 0.0f;
    append_vu_render_record(&position, &coordinate);
    coordinate.x = width;
    coordinate.y = height;
    position.x += width * 0.8f;
    position.y += height * 0.8f;
    append_vu_render_record(&position, &coordinate);
    flush_render_packet_batch();
    vu_copy(&position, ((Node *)g_mode_reset_word_004284DC->layout->data)->children[1]->holder->data);
    resource = g_mode_reset_word_004284DC->resource;
    resource += ((s32 *)(*(s32 *)(resource + 0x14) +
                         (s32)resource))[D_004C71B0[0] + 0x1B - *(s32 *)(resource + 0x18)];
    width = *(s16 *)(resource + 0x10);
    height = *(s16 *)(resource + 0x12);
    func_00137930(0x40000C24, 0, D_004C71B0[0] + 0x1B, 0x44, 5);
    position.x -= width * 0.5f * 0.8f;
    coordinate.x = 0.0f;
    position.y -= height * 0.5f * 0.8f;
    position.z -= 10.0f;
    coordinate.y = 0.0f;
    coordinate.z = 1.0f;
    coordinate.w = 1.0f;
    append_vu_render_record(&position, &coordinate);
    coordinate.x = width;
    coordinate.y = height;
    position.x += width * 0.8f;
    position.y += height * 0.8f;
    append_vu_render_record(&position, &coordinate);
    flush_render_packet_batch();
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(0, saved);
}
