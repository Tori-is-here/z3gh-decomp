#include "m2c_prelude.h"

#include "vector4.h"
#include "vu_inline.h"

typedef struct Streak {
    struct Streak *next;
    struct Streak *previous;
    s32 unknown_08;
    s32 mode;
    Vector4 start;
    Vector4 finish;
    Vector4 start_color;
    Vector4 finish_color;
} Streak;

typedef struct Descriptor {
    u8 unknown_00[0x50];
    f32 start_width;
    f32 finish_width;
    u8 unknown_58[0x24];
    s32 texture;
} Descriptor;

typedef struct Node {
    u8 unknown_00[0x14];
    Descriptor *descriptor;
    u8 unknown_18[0x24];
    Streak *first;
    s32 unknown_40;
    Streak *end;
} Node;

typedef struct Color {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} Color;

extern Vector4 *D_00427EA8;
extern const Color D_00404740[];
extern s32 D_00427F10;
extern s32 D_00427F14;
extern s32 D_00427F18;
extern void queue_zbuf_register_update(s32, s32);
extern void func_00136E80(s32, s32, void *, s64);
extern void func_00137320(s32, s32, void *, s32, u64, u64);
extern void func_00138290(Vector4 *, Vector4 *);
extern void func_001383D0(Vector4 *, Vector4 *, Vector4 *, Vector4 *);
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, void *);

static inline void copy(void *target, void *source)
{
    vu_copy(target, source);
}

static inline void put_vertex(void *position, void *color, void *coordinate, void *tint)
{
    Vector4 *packet = D_00427EA8 - 1;
    copy(&packet[0], position);
    copy(&packet[1], color);
    copy(&packet[2], coordinate);
    copy(&packet[3], tint);
    D_00427EA8 = packet + 4;
}

/* Draws the streaks of a list as gradient lines, as flat strips or as textured strips. */
void func_00204120(void *data)
{
    Node *node;
    Streak *end;
    Streak *streak;
    Descriptor *descriptor;
    node = data;
    descriptor = node->descriptor;
    end = (Streak *)&node->end;
    streak = node->first;
    queue_zbuf_register_update(0, 1);
    if (streak->mode == 0) {
        func_00136E80(0, 0x812, NULL, 0x44);
        for (; streak != end; streak = streak->next)
            func_001383D0(&streak->start, &streak->start_color, &streak->finish, &streak->finish_color);
        flush_render_packet_batch();
    } else if (streak->mode == 1) {
        Vector4 side;
        Vector4 corners[4];
        func_00137320(1, 0x812, NULL, -1, 0x44, 0);
        while (streak != end) {
            vu_subtract(&side, &streak->finish, &streak->start);
            side.position.x = streak->finish.position.y - streak->start.position.y;
            side.position.y = streak->start.position.x - streak->finish.position.x;
            scale_normalize_xyz_copy_and_return_length(descriptor->start_width, &side, &side);
            vu_add(&corners[0], &streak->start, &side);
            vu_subtract(&corners[1], &streak->start, &side);
            scale_normalize_xyz_copy_and_return_length(descriptor->finish_width, &side, &side);
            vu_add(&corners[2], &streak->finish, &side);
            vu_subtract(&corners[3], &streak->finish, &side);

            func_00138290(&corners[0], &streak->start_color);
            func_00138290(&corners[1], &streak->start_color);
            func_00138290(&corners[2], &streak->finish_color);
            func_00138290(&corners[3], &streak->finish_color);
            emit_render_packet_state(-1);
            streak = streak->next;
        }
        flush_render_packet_batch();
    } else if (streak->mode == 2) {
        Vector4 side;
        Vector4 corners[4];
        f32 coordinates[4][4];
        Color tint;
        coordinates[0][0] = 0.0f;
        coordinates[0][1] = 0.0f;
        coordinates[0][2] = 1.0f;
        coordinates[0][3] = 1.0f;
        coordinates[1][0] = 1.0f;
        coordinates[1][1] = 0.0f;
        coordinates[1][2] = 1.0f;
        coordinates[1][3] = 1.0f;
        coordinates[2][0] = 0.0f;
        coordinates[2][1] = 1.0f;
        coordinates[2][2] = 1.0f;
        coordinates[2][3] = 1.0f;
        coordinates[3][0] = 1.0f;
        coordinates[3][1] = 1.0f;
        coordinates[3][2] = 1.0f;
        coordinates[3][3] = 1.0f;
        func_00137320(1, 0x836, NULL, descriptor->texture, 0x44, 0);
        while (streak != end) {
            s32 i;
            vu_subtract(&side, &streak->finish, &streak->start);
            side.position.x = streak->finish.position.y - streak->start.position.y;
            side.position.y = streak->start.position.x - streak->finish.position.x;
            scale_normalize_xyz_copy_and_return_length(descriptor->start_width, &side, &side);
            vu_add(&corners[0], &streak->start, &side);
            vu_subtract(&corners[1], &streak->start, &side);
            scale_normalize_xyz_copy_and_return_length(descriptor->finish_width, &side, &side);
            vu_add(&corners[2], &streak->finish, &side);
            vu_subtract(&corners[3], &streak->finish, &side);

            tint = *D_00404740;
            if (D_00427F18 >= 0x3E)
                emit_render_packet_state(-1);
            for (i = 0; i < 4; i++)
                put_vertex(&corners[i], i < 2 ? (void *)&streak->start_color : (void *)&streak->finish_color,
                           coordinates[i], &tint);
            D_00427F10 += 12;
            D_00427F14 += 12;
            D_00427F18 += 4;
            emit_render_packet_state(-1);
            streak = streak->next;
        }
        flush_render_packet_batch();
    }
    queue_zbuf_register_update(0, 0);
}
