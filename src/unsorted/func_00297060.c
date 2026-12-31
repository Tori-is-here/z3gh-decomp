#include "m2c_prelude.h"

typedef struct Offset {
    f32 x, y;
} Offset;

typedef struct Descriptor {
    u8 unknown_00[8];
    s32 frames;
    u8 unknown_0C[4];
} Descriptor;

typedef struct Group {
    u8 unknown_00[0x14];
    Descriptor *descriptors;
} Group;

typedef struct Object {
    u8 unknown_000[0x424];
    f32 frame;
    u8 unknown_428[0x40];
    Group *groups[1];
} Object;

typedef struct Motion {
    s32 number;
    f32 length;
    f32 frame;
    f32 effect_frame;
} Motion;

typedef struct Scene {
    u8 unknown_0000[0x2EC];
    void *effects[13];
    Object *objects[13];
    Motion motions[13];
    u8 unknown_0424[0x1690];
    s8 mode;
    u8 unknown_1AB5[3];
    Offset offsets[5];
} Scene;

typedef struct Actor {
    u8 unknown_0000[0x11D0];
    u32 heading;
} Actor;

extern Scene *g_mode_reset_word_00428454;
extern f32 D_0042803C;
extern Actor *D_0055ECC4[];
extern f32 D_0055ECE4[];
extern f32 D_0044AAB8[], D_0044AABC[], D_0044AAC0[], D_0044AAC4[];
extern f32 D_0044AAF8[], D_0044AAFC[], D_0044AB00[], D_0044AB04[];
extern void update_motion_parameter_sets(Object *, u32);
extern void apply_motion_object_blend(Object *, f32, f32);
extern void install_character_transform_resource_context(Object *);
extern void store_effect_template_block_index(u32);
extern void process_masked_effect_track_set(void *, void *, f32);
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);

static inline s32 get_length(Object *object, s32 number)
{
    return object->groups[number >> 16]->descriptors[number & 0xFFFF].frames;
}

static inline void wrap_down(Offset *offset)
{
    while (offset->x >= 1.0f)
        offset->x -= 1.0f;
    while (offset->y >= 1.0f)
        offset->y -= 1.0f;
}

static inline void wrap(Offset *offset)
{
    while (offset->x < 0.0f)
        offset->x += 1.0f;
    while (offset->x >= 1.0f)
        offset->x -= 1.0f;
    while (offset->y < 0.0f)
        offset->y += 1.0f;
    while (offset->y >= 1.0f)
        offset->y -= 1.0f;
}

/* Moves the background objects and scrolls the four sky textures. */
void func_00297060(void)
{
    s32 i;
    Object **object;
    void **effect;
    Motion *motion;
    Scene *scene;
    Offset *offsets;
    f32 sine;
    f32 cosine;
    f32 speed;

    object = g_mode_reset_word_00428454->objects;
    effect = g_mode_reset_word_00428454->effects;
    motion = g_mode_reset_word_00428454->motions;
    for (i = 0; i < 13; i++, object++, motion++, effect++) {
        if (*object != NULL) {
            (*object)->frame = motion->frame;
            update_motion_parameter_sets(*object, 0);
            apply_motion_object_blend(*object, 0.0f, 1.0f);
            install_character_transform_resource_context(*object);
            motion->length = get_length(*object, motion->number);
            motion->frame += D_0042803C;
            if (motion->frame >= motion->length)
                motion->frame -= motion->length;
        }
        if (*effect != NULL) {
            store_effect_template_block_index(i);
            if (*object != NULL) {
                process_masked_effect_track_set(*effect, NULL, motion->frame);
            } else {
                process_masked_effect_track_set(*effect, NULL, motion->effect_frame);
                motion->effect_frame += D_0042803C;
            }
        }
    }
    speed = D_0055ECE4[0];
    lookup_phase_sine_cosine(D_0055ECC4[0]->heading, &sine, &cosine);
    scene = g_mode_reset_word_00428454;
    scene->offsets[0].x += 0.0001f;
    scene->offsets[0].y += 0.0001f;
    scene->offsets[0].x -= 0.0001f * (sine * speed);
    scene->offsets[0].y += 0.0001f * (cosine * speed);
    offsets = scene->offsets;
    wrap(&offsets[0]);
    offsets[1].x += 0.0001f;
    offsets[1].y += 0.0001f;
    offsets[1].x -= 0.0002f * (sine * speed);
    offsets[1].y += 0.0002f * (cosine * speed);
    wrap(&offsets[1]);
    offsets[2].x += 0.0008f;
    offsets[2].y += 0.0008f;
    wrap_down(&offsets[2]);
    offsets[3].x += 0.0004f;
    offsets[3].y += 0.0004f;
    wrap_down(&offsets[3]);
    switch (g_mode_reset_word_00428454->mode) {
    case 0:
    case 2:
        offsets[4].x += 0.001f;
        offsets[4].y += 0.0015f;
        wrap_down(&offsets[4]);
        break;
    case 1:
        break;
    }
    D_0044AAB8[0] = offsets[0].x;
    D_0044AAF8[0] = offsets[0].y;
    D_0044AABC[0] = offsets[1].x;
    D_0044AAFC[0] = offsets[1].y;
    D_0044AAC0[0] = offsets[2].x;
    D_0044AB00[0] = offsets[2].y;
    D_0044AAC4[0] = offsets[3].x;
    D_0044AB04[0] = offsets[3].y;
}
