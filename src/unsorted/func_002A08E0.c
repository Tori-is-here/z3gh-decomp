#include "m2c_prelude.h"

typedef struct Request {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x3A];
    void *data;
    u8 unknown_44[0xC];
    void *resource;
} Request;

typedef struct Values {
    u8 unknown_00[0x20];
    f32 position[4];
    u8 unknown_30[0x20];
    f32 color[4];
} Values;

typedef struct Node {
    u8 unknown_00[0x30];
    Values *values;
} Node;

typedef struct Motions {
    s32 ids[2];
} Motions;

typedef struct Model {
    u8 unknown_00[0x1C];
    Motions *motions;
} Model;

typedef struct Image {
    u8 unknown_00[0x10];
    s16 width;
    s16 height;
} Image;

typedef struct Images {
    u8 unknown_00[0x14];
    s32 table;
    s32 first;
} Images;

typedef struct Display {
    Request *requests[4];
    Request *loaded[4];
    u8 unknown_020[0x38];
    Model *model;
    u8 unknown_05C[4];
    Images *images;
    u8 unknown_064[4];
    Node *node;
    u8 unknown_06C[0x144];
    s8 number;
    s8 state;
    s8 motion;
} Display;

extern Display *g_mode_reset_word_00428464;
extern s32 update_render_state_token_pair(s32, s32);
extern void queue_zbuf_register_update(s32, s32);
extern void func_00294A50(void *);
extern void collect_and_render_records_for_node(Node *);
extern void func_00137930(s32, f32 *, s32, u64, u64);
extern void append_vu_render_record(f32 *, f32 *);
extern void flush_render_packet_batch(void);
extern void release_file_request(Request *, s32);
extern void dispatch_registered_resource_format(void *);
extern void collect_render_node_graph(Node *, s32);
extern Node *acquire_render_record_node(s32, f32);
extern void func_00295050(void *, Node **, Images *, s32, s32, s32);
extern s32 func_00230260(Node *);

static inline void start_motion(void *task, s32 index)
{
    if (g_mode_reset_word_00428464->node != NULL)
        collect_render_node_graph(g_mode_reset_word_00428464->node, 1);
    g_mode_reset_word_00428464->node =
        acquire_render_record_node(g_mode_reset_word_00428464->model->motions->ids[index], 0.0f);
    func_00295050(task, &g_mode_reset_word_00428464->node, g_mode_reset_word_00428464->images, 0x500000, 0,
                  0);
    g_mode_reset_word_00428464->state = 2;
}

static inline Image *get_image(Images *images, s32 number)
{
    return (Image *)((u8 *)images + ((s32 *)(images->table + (s32)images))[number - images->first]);
}

static inline void draw_number(void)
{
    f32 position[4];
    f32 coordinate[4];
    s32 number;
    Image *image;
    f32 width;
    f32 height;
    Values *values;

    values = g_mode_reset_word_00428464->node->values;
    position[0] = values->position[0];
    position[1] = values->position[1];
    position[2] = values->position[2];
    position[3] = values->position[3];
    number = g_mode_reset_word_00428464->number + 2;
    image = get_image(g_mode_reset_word_00428464->images, g_mode_reset_word_00428464->number + 2);
    width = image->width;
    height = image->height;
    func_00137930(0x40000924, g_mode_reset_word_00428464->node->values->color, number, 0x44, 5);
    position[0] -= width;
    position[1] -= 0.5f * height;
    position[2] -= 10.0f;
    coordinate[0] = 0.0f;
    coordinate[1] = 0.0f;
    coordinate[2] = 1.0f;
    coordinate[3] = 1.0f;
    append_vu_render_record(position, coordinate);
    position[0] += width;
    position[1] += height;
    coordinate[0] = width;
    coordinate[1] = height;
    append_vu_render_record(position, coordinate);
    flush_render_packet_batch();
}

/* Updates a panel: waits for its files, plays its motions and draws a number on it. */
void func_002A08E0(void *task)
{
    s32 saved;
    s32 i;

    switch (g_mode_reset_word_00428464->state) {
    case 0:
        if (g_mode_reset_word_00428464->requests[1] != NULL &&
            g_mode_reset_word_00428464->requests[1]->state != 3)
            return;
        for (i = 0; i <= 1; i++) {
            if (g_mode_reset_word_00428464->requests[i] != NULL) {
                g_mode_reset_word_00428464->loaded[i] = g_mode_reset_word_00428464->requests[i]->data;
                g_mode_reset_word_00428464->requests[i]->data = NULL;
                release_file_request(g_mode_reset_word_00428464->requests[i], 0);
                g_mode_reset_word_00428464->requests[i] = NULL;
                dispatch_registered_resource_format(g_mode_reset_word_00428464->loaded[i]->resource);
            }
        }
        g_mode_reset_word_00428464->model = g_mode_reset_word_00428464->loaded[0]->resource;
        g_mode_reset_word_00428464->images = g_mode_reset_word_00428464->loaded[1]->resource;
        g_mode_reset_word_00428464->state = 1;
        switch (g_mode_reset_word_00428464->motion) {
        case 0:
            start_motion(task, 0);
            break;
        case 1:
            start_motion(task, 1);
            break;
        }
        break;
    case 1:
        return;
    case 2:
        break;
    }
    saved = update_render_state_token_pair(2, 0x30402);
    queue_zbuf_register_update(2, 1);
    func_00294A50(task);
    collect_and_render_records_for_node(g_mode_reset_word_00428464->node);
    draw_number();
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(2, saved);
    if (g_mode_reset_word_00428464->motion == 1 && func_00230260(g_mode_reset_word_00428464->node) == 0xFF)
        g_mode_reset_word_00428464->state = 1;
}
