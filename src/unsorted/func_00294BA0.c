#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Track {
    u8 unknown_00[0x1C];
    Vector *origin;
} Track;

typedef struct Model {
    s32 unknown_00;
    Track *track;
} Model;

typedef struct Bone {
    s32 unknown_00;
    struct Bone *child;
    struct Bone *next;
    s32 unknown_0C;
    Model *model;
} Bone;

typedef struct Sprite {
    u8 unknown_00[0x18];
    s16 frame;
    u8 unknown_1A[0x26];
    f32 color[4];
} Sprite;

typedef struct Node {
    Bone *root;
    u8 unknown_04[8];
    s32 kind;
    u8 unknown_10[0x20];
    Sprite *sprite;
} Node;

typedef struct Assets {
    u8 unknown_00[0x14];
    void **models;
    u8 unknown_18[4];
    void **tracks;
} Assets;

typedef struct Extra {
    s32 frame;
    u8 unknown_04[0xC];
    f32 color[4];
} Extra;

typedef struct Picture {
    u16 flags;
    s16 next;
    void *textures;
    s32 texture_flags;
    Node **node;
    Extra *extra;
    Vector *position;
    Assets *assets;
    f32 step;
    f32 *color;
} Picture;

typedef struct Task {
    u8 unknown_00[0x30];
    Picture picture;
} Task;

typedef struct Tint {
    f32 color[4];
    u8 bytes[4];
    s32 mode;
    s32 unknown_18;
    s32 unknown_1C;
} Tint;

extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern Node *acquire_render_record_node(void *, f32);
extern void advance_render_animation_node(Node *, f32);
extern void apply_render_color_record(Tint *);
extern void apply_render_position_vector(Vector *);
extern Node *build_render_node_from_source(void *, f32);
extern void collect_render_node_graph(Node *, s32);
extern void collect_render_queue_records(Node *);
extern s32 func_00230260(Node *);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

/* Finds the first bone that carries a model and gives the place where that model starts. */
static inline Vector *get_model_origin(Bone *bone)
{
    return bone->model->track->origin;
}

/* Draws a picture, changes to the next one when it has ended, and gives it its place and color. */
void func_00294BA0(Task *task)
{
    Picture *picture = &task->picture;
    Node *node = *picture->node;
    Vector place;
    Tint tint;

    use_textures(picture->textures, picture->texture_flags);
    if (picture->position != 0) {
        push_render_state_record(0);
        if (picture->flags & 1) {
            place.x = picture->position->x;
            place.y = picture->position->y;
            place.z = 0.0f;
            place.w = 1.0f;
            apply_render_position_vector(&place);
        } else {
            if (node->kind == 1) {
                vu_subtract(&place, picture->position, ((Model *)node->root)->track->origin);
            } else {
                Bone *bone = node->root;

                while (bone->model == 0) {
                    if (bone->child != 0)
                        bone = bone->child;
                    else if (bone->next != 0)
                        bone = bone->next;
                    else
                        break;
                }
                vu_subtract(&place, picture->position, get_model_origin(bone));
            }
            place.z = 0.0f;
            apply_render_position_vector(&place);
        }
    }
    if (picture->color != 0) {
        f32 *color;

        if (picture->position == 0)
            push_render_state_record(0);
        color = picture->color;
        tint.color[0] = color[0];
        tint.color[1] = color[1];
        tint.color[2] = color[2];
        tint.color[3] = color[3];
        tint.mode = 0x44;
        tint.bytes[0] = 0;
        tint.bytes[1] = 0;
        tint.bytes[2] = 0;
        tint.bytes[3] = 0;
        tint.unknown_18 = 0;
        tint.unknown_1C = 0;
        apply_render_color_record(&tint);
    }
    for (;;) {
        advance_render_animation_node(node, picture->step);
        if (func_00230260(node) != 0xFF)
            break;
        if (picture->next == -1)
            break;
        collect_render_node_graph(node, 1);
        if (picture->next & 0x8000)
            node = build_render_node_from_source(picture->assets->models[picture->next & 0x7FFF], 0.0f);
        else
            node = acquire_render_record_node(picture->assets->tracks[picture->next], 0.0f);
        *picture->node = node;
        picture->next = -1;
    }
    if (picture->extra != 0) {
        Extra *extra = picture->extra;

        node->sprite->frame = extra->frame;
        if (!(picture->flags & 2)) {
            Sprite *sprite = node->sprite;

            sprite->color[0] = extra->color[0];
            sprite->color[1] = extra->color[1];
            sprite->color[2] = extra->color[2];
            sprite->color[3] = extra->color[3];
        }
    }
    collect_render_queue_records(node);
    if (picture->position != 0 || picture->color != 0)
        pop_render_state_record();
}
