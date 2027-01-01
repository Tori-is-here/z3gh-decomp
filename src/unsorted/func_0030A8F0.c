#include "m2c_prelude.h"
#include "vu_inline.h"
#include "vector4.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Record {
    u8 unknown_00[8];
    s32 blend;
    u8 unknown_0C[0xC];
    s16 texture;
    u8 unknown_1A[6];
    Vector position;
    f32 left, top, right, bottom;
    f32 u0, v0, u1, v1;
    Vector color;
} Record;

typedef struct Assets {
    u8 unknown_00[0x1C];
    void **timelines;
} Assets;

typedef struct View {
    u8 unknown_00[0x30];
    f32 x, y, zoom;
} View;

typedef struct Board {
    s32 unknown_00[2];
    s32 time;
} Board;

typedef struct Map {
    u8 unknown_00[0x30];
    Assets *assets;
    u8 unknown_34[0x10];
    View *view;
    u8 unknown_48[0x64];
    Board board;
} Map;

extern Vector D_00411CE0;
extern s8 D_00584B92[];
extern Map *D_00428554;
extern f32 D_0042803C;
extern Record *acquire_render_record_buffer(void *, f32);
extern void append_vu_render_record(Vector *, Vector *);
extern void emit_tiled_quad_packet(f32, s32, Vector4 *, s32, s32, s32);
extern void enqueue_render_graph_record(Record *, s32);
extern void flush_render_packet_batch(void);
extern void func_00137930(s32, void *, s32, s32, s32);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void push_render_state_record(const void *);
extern void render_record_if_active(Record *);
extern s32 update_render_state_token_pair(s32, u32);

static inline Record *get_record(Assets *assets, s32 number, f32 time)
{
    return acquire_render_record_buffer(assets->timelines[number], time);
}

static inline f32 absolute(register f32 value)
{
    register f32 result;

    asm volatile {
        abs.s result, value
    }
    return result;
}

static inline f32 blend(f32 from, f32 to, f32 ratio)
{
    return from + ratio * (to - from);
}

static inline f32 get_ratio(f32 zoom)
{
    return 1.0f - zoom / 100.0f;
}

static inline f32 grow(f32 to, f32 ratio)
{
    f32 size = 1.0f;

    if (ratio > 0.0f)
        size = 1.0f + (to - 1.0f) * ratio;
    return size;
}

static inline f32 get_scale(f32 ratio, f32 height, f32 size)
{
    f32 scale = (height / absolute(size));

    if (scale <= 1.0f)
        scale = 1.0f;
    else
        scale = grow(scale, ratio);
    return scale;
}

static inline void render_shadow(Record *record)
{
    record->texture = 0x45;
    record->blend = 2;
    vu_clear(&record->color);
    render_record_if_active(record);
}

/* Draws the tournament board: a frame of three pieces that grows with the zoom and with the number of rounds,
 * and a pattern repeated along it. */
void func_0030A8F0(void)
{
    f32 limit;
    Assets *assets = D_00428554->assets;
    s32 level = D_00584B92[0];
    f32 width = ((1 << level) - 1) * 100 + 400 + level * 5;
    f32 height = 50.0f + ((level + 1) * 100 + 136);
    Vector offset;
    Board *board;
    Record *left, *right, *middle, *pattern;
    f32 ratio, scale;
    s32 saved;
    s32 i;

    push_render_state_record(NULL);
    load_default_render_state_record(NULL);
    offset.z = 0.0f;
    offset.x = D_00428554->view->x;
    offset.y = D_00428554->view->y;
    vu_negate(&offset, &offset);
    board = &D_00428554->board;
    left = get_record(assets, 51, board->time * D_0042803C);
    middle = get_record(assets, 51, board->time * D_0042803C);
    right = get_record(assets, 52, board->time * D_0042803C);
    ratio = get_ratio(D_00428554->view->zoom);
    scale = get_scale(ratio, height, left->top - left->bottom);
    if (scale != 1.0f) {
        left->position.x = (width / -2.0f - left->position.x) * ratio + left->position.x;
        right->position.x += ratio * (width / 2.0f - right->position.x);
    }
    vu_add(&right->position, &right->position, &D_00411CE0);
    vu_add(&right->position, &right->position, &offset);
    right->top *= scale;
    right->bottom *= scale;
    right->left *= scale;
    vu_add(&left->position, &left->position, &D_00411CE0);
    vu_add(&left->position, &left->position, &offset);
    left->top *= scale;
    left->bottom *= scale;
    left->right *= scale;
    vu_add(&middle->position, &middle->position, &D_00411CE0);
    vu_add(&middle->position, &middle->position, &offset);
    middle->top *= scale;
    middle->bottom *= scale;
    middle->position.x = left->position.x + left->right;
    middle->left = 0.0f;
    middle->right = right->position.x + right->left - middle->position.x;
    middle->u0 = 115.0f;
    middle->u1 = 115.0f;
    if (left->position.x + left->right > 0.0f)
        render_record_if_active(left);
    limit = 1000.0f;
    if (right->position.x + right->left < limit)
        render_record_if_active(right);
    if (middle->position.x + middle->left < 0.0f)
        middle->left = -middle->position.x;
    if (middle->position.x + middle->right > limit)
        middle->right = limit - middle->position.x;
    render_record_if_active(middle);
    {
        Vector4 color = {0.0f, 0.0f, 0.0f, 1.0f};

        emit_tiled_quad_packet(0.0f, 0x900, &color, -1, 0x48, 0);
    }
    if (left->position.x + left->right > 0.0f)
        render_shadow(left);
    if (right->position.x + right->left < limit)
        render_shadow(right);
    render_shadow(middle);
    pattern = acquire_render_record_buffer(assets->timelines[168], 0.0f);
    vu_copy(&pattern->position, &left->position);
    pattern->right *= scale;
    pattern->top = left->top;
    pattern->bottom = left->bottom;
    saved = update_render_state_token_pair(0, 0x34000);
    {
        Vector points[2] = {{0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};

        points[0].x = pattern->position.x + pattern->left;
        points[0].y = pattern->position.y + pattern->top;
        ((f32 *)points)[4] = pattern->position.x + pattern->right;
        points[1].y = pattern->position.y + pattern->bottom;
        {
            Vector coordinates[2] = {0};

            coordinates[0].x = pattern->u0;
            coordinates[0].y = pattern->v0;
            ((f32 *)coordinates)[4] = pattern->u1;
            coordinates[1].y = pattern->v1;
            func_00137930(0x40000924, &pattern->color, pattern->texture, 0x44, 0);
            for (i = 0; i < 200000; i++) {
                append_vu_render_record(&points[0], &coordinates[0]);
                append_vu_render_record(&points[1], &coordinates[1]);
                points[0].x += absolute(pattern->right - pattern->left);
                (&points[1])->x += absolute(pattern->right - pattern->left);
                if (points[0].x > limit)
                    break;
            }
        }
    }
    flush_render_packet_batch();
    update_render_state_token_pair(0, saved);
    enqueue_render_graph_record(left, 1);
    enqueue_render_graph_record(middle, 1);
    enqueue_render_graph_record(right, 1);
    enqueue_render_graph_record(pattern, 1);
    pop_render_state_record();
    board->time++;
}
