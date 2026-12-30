#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Node { s32 flags; void *positions, *rotations, *effect; u8 unknown_10[8]; struct Node *next; s32 length; Vector color; } Node;
typedef struct Record { s32 unknown_00, flags; u8 unknown_08[0x28]; Vector color; } Record;
extern void sample_render_track_a(f32, void *, void *, s32);
extern void sample_render_track_b(f32, void *, void *, s32);
extern void sample_render_track_c(f32, void *, void *, s32);
extern void sample_render_track_d(f32, void *, void *, s32);
extern void apply_render_effect(void *, void *, void *, void *, f32);
extern void func_0022AAC0(void *, void *, void *, void *, void *);
extern void (*D_0042831C)(void *, void *, void *, void *, void *, void *);
static inline void sample_a(Node *node, f32 time, void *out)
{
    while (node->next) {
        f32 length = node->length;
        if (!(length <= time))
            break;
        node = node->next;
        time -= length;
    }
    sample_render_track_a(time, node->positions, out, -1);
}
static inline void sample_b(Node *node, f32 time, void *out)
{
    while (node->next) {
        f32 length = node->length;
        if (!(length <= time))
            break;
        node = node->next;
        time -= length;
    }
    sample_render_track_b(time, node->rotations, out, -1);
}
static inline void sample_c(Node *node, f32 time, void *out)
{
    while (node->next) {
        f32 length = node->length;
        if (!(length <= time))
            break;
        node = node->next;
        time -= length;
    }
    sample_render_track_c(time, node->positions, out, -1);
}
static inline void sample_d(Node *node, f32 time, void *out)
{
    while (node->next) {
        f32 length = node->length;
        if (!(length <= time))
            break;
        node = node->next;
        time -= length;
    }
    sample_render_track_d(time, node->rotations, out, -1);
}
static inline s32 is_zero(f32 value)
{
    return 0.0f == value;
}
static inline s32 is_clear(Vector *vector)
{
    return vector->x == 0.0f && vector->z == 0.0f && vector->y == 0.0f && vector->w == 0.0f;
}
void build_render_record_from_timeline(Node *node, Record *record, f32 time)
{
    f32 position[8];
    f32 rotation[8];
    f32 scale[8];
    f32 angle[8];
    while (node->next) {
        f32 length = node->length;
        if (!(length <= time))
            break;
        node = node->next;
        time -= length;
    }
    sample_a(node, time, position);
    sample_b(node, time, rotation);
    sample_c(node, time, scale);
    sample_d(node, time, angle);
    if (is_clear(&node->color)) {
        if (node->effect)
            apply_render_effect(node->effect, scale, angle, position, time);
        return;
    }
    vu_copy(&record->color, &node->color);
    record->flags |= 1;
    record->flags |= node->flags & 6;
    if (node->flags & 0xFF00) {
        if (D_0042831C)
            D_0042831C(node, record, scale, angle, position, rotation);
    }
    func_0022AAC0(record, scale, angle, position, rotation);
    if (node->effect)
        apply_render_effect(node->effect, scale, angle, position, time);
}
