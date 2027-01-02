#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"
typedef struct Streak Streak;
struct Streak {
    Streak *next;
    Streak *previous;
    f32 age;
    u32 flags;
    Vector4 position;
    Vector4 velocity;
    Vector4 start_color;
    Vector4 end_color;
    f32 left, top, right, bottom;
    f32 length;
    f32 start_width;
    f32 end_width;
};
typedef struct Descriptor {
    u8 unknown_00[8];
    u32 flags;
    u8 unknown_0C[0xB4];
    s32 blend;
    s32 texture;
} Descriptor;
typedef struct Record {
    u8 unknown_00[0x14];
    Descriptor *descriptor;
    u8 unknown_18[0x24];
    Streak *first;
    u8 unknown_40[4];
    Streak *end;
} Record;
extern u32 D_00427918;
extern Vector4 *D_0042823C;
extern u64 D_00404620[];
extern Vector4 D_004D3470[];
extern void queue_zbuf_register_update(s32, s32);
extern s32 update_render_state_token_pair(s32, u32);
extern void set_render_dispatch_mode(s32);
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern void func_00135140(s32, u32, void *, s32, u64, s32);
extern void func_001367F0(Vector4 *, Vector4 *, Vector4 *);
extern void func_001368D0(Vector4 *, Vector4 *, Vector4 *, Vector4 *);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(f32, void *, const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
/* Draws a list of streaks, each one a quad between its tail and its head that is turned towards the camera.
 */
static inline void vu_add_210(void *b, void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}
void func_00207110(Record *record)
{
    u64 blend = 0;
    Descriptor *descriptor = record->descriptor;
    Streak *streak = record->first;
    Streak *end = (Streak *)&record->end;
    s32 count = 0;
    u32 mode = 0x12;
    s32 is_first = 1;
    u32 token = D_00427918;
    Vector4 corners[4];
    s32 texture;
    if (descriptor->flags & 1) {
        mode |= 0x800;
        blend = D_00404620[descriptor->blend];
    }
    if (descriptor->flags & 2)
        mode |= 0x1000;
    queue_zbuf_register_update(0, (descriptor->flags & 0x2000000) != 0);
    if (!(descriptor->flags & 0x1000000))
        update_render_state_token_pair(0, (D_00427918 & 0xFFF9FFFF) | 0x20000);
    set_render_dispatch_mode(1);
    if (descriptor->flags & 0x1000) {
        Vector4 coordinates[4];
        Vector4 direction;
        Vector4 view;
        Vector4 side;
        Vector4 ends[2]; /* head, tail */
        Vector4 start_color;
        Vector4 end_color;
        texture = descriptor->texture;
        mode |= 0x24;
        if (streak != end) {
            Vector4 *base = &ends[1];
            do {
                if (!(streak->flags & 1)) {
                    void *camera = D_004D3470;
                    Vector4 *start;
                    Vector4 *finish;
                    if (D_0042823C) {
                        vu_multiply(&start_color, &streak->start_color, D_0042823C);
                        start = &start_color;
                        vu_multiply(&end_color, &streak->end_color, D_0042823C);
                        finish = &end_color;
                    } else {
                        start = &streak->start_color;
                        finish = &streak->end_color;
                    }
                    normalize_xyz_copy_and_return_length(&direction, &streak->velocity);
                    vu_copy(base, &streak->position);
                    scale_vector4(streak->length, &ends[0], &direction);
                    {
                        Vector4 *place = &ends[0];
                        vu_add(place, place, &streak->position);
                    }
                    vu_subtract(&view, base, camera);
                    vu_cross(&side, &direction, &view);
                    normalize_vector3_in_place(&side);
                    scale_vector4(streak->end_width, &direction, &side);
                    vu_add_210(&direction, &ends[0], &corners[0]);
                    vu_subtract(&corners[1], &ends[0], &direction);
                    scale_vector4(streak->start_width, &direction, &side);
                    vu_add(&corners[2], base, &direction);
                    vu_subtract(&corners[3], base, &direction);
                    coordinates[0].v[0] = streak->left;
                    coordinates[0].v[1] = streak->top;
                    coordinates[0].v[2] = 1.0f;
                    coordinates[0].v[3] = 1.0f;
                    coordinates[1].v[0] = streak->right;
                    coordinates[1].v[1] = streak->top;
                    coordinates[1].v[2] = 1.0f;
                    coordinates[1].v[3] = 1.0f;
                    coordinates[2].v[0] = streak->left;
                    coordinates[2].v[1] = streak->bottom;
                    coordinates[2].v[2] = 1.0f;
                    coordinates[2].v[3] = 1.0f;
                    coordinates[3].v[0] = streak->right;
                    coordinates[3].v[1] = streak->bottom;
                    coordinates[3].v[2] = 1.0f;
                    coordinates[3].v[3] = 1.0f;
                    if (count == 128) {
                        is_first = 1;
                        count = 0;
                        flush_render_packet_batch();
                        set_render_dispatch_mode(is_first);
                    }
                    if (is_first) {
                        func_00135140(1, mode, NULL, texture, blend, 0);
                        texture = -1;
                        is_first = 0;
                    } else {
                        emit_render_packet_state(-1);
                    }
                    func_001367F0(&corners[0], finish, &coordinates[0]);
                    func_001367F0(&corners[1], finish, &coordinates[1]);
                    func_001367F0(&corners[2], start, &coordinates[2]);
                    func_001367F0(&corners[3], start, &coordinates[3]);
                    count++;
                }
                streak = streak->next;
            } while (streak != end);
        }
    } else {
        Vector4 direction;
        Vector4 side;
        Vector4 view;
        Vector4 ends[2]; /* head, tail */
        if (streak != end) {
            Vector4 *base = &ends[1];
            do {
                if (!(streak->flags & 1)) {
                    void *camera = D_004D3470;
                    Vector4 *start = &streak->start_color;
                    Vector4 *finish = &streak->end_color;
                    normalize_xyz_copy_and_return_length(&direction, &streak->velocity);
                    vu_copy(base, &streak->position);
                    scale_vector4(streak->length, &ends[0], &direction);
                    {
                        Vector4 *place = &ends[0];
                        vu_add(place, place, &streak->position);
                    }
                    vu_subtract(&view, base, camera);
                    vu_cross(&side, &direction, &view);
                    scale_normalize_xyz_copy_and_return_length(streak->end_width, &direction, &side);
                    vu_add_210(&direction, &ends[0], &corners[0]);
                    vu_subtract(&corners[1], &ends[0], &direction);
                    scale_normalize_xyz_copy_and_return_length(streak->start_width, &direction, &side);
                    vu_add(&corners[2], base, &direction);
                    vu_subtract(&corners[3], base, &direction);
                    if (count == 128) {
                        is_first = 1;
                        count = 0;
                        flush_render_packet_batch();
                        set_render_dispatch_mode(is_first);
                    }
                    if (is_first) {
                        func_00135140(1, mode, NULL, -1, blend, 0);
                        is_first = 0;
                    } else {
                        emit_render_packet_state(-1);
                    }
                    func_001368D0(&corners[0], finish, &corners[1], finish);
                    func_001368D0(&corners[2], start, &corners[3], start);
                    count++;
                }
                streak = streak->next;
            } while (streak != end);
        }
    }
    flush_render_packet_batch();
    set_render_dispatch_mode(0);
    update_render_state_token_pair(0, token);
}
