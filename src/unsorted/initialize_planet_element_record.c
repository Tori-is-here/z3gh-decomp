#include "m2c_prelude.h"

typedef struct Joint {
    u8 unknown_00[0x30];
    s32 cached[3];
    u8 unknown_3C[4];
} Joint;

typedef struct Track {
    s32 key;
    u8 unknown_04[4];
    f32 time;
    f32 limit;
    Joint *joints;
} Track;

typedef struct Motions {
    u8 unknown_00[0x10];
    s32 length;
} Motions;

typedef struct Model {
    u8 unknown_000[0x418];
    s32 joint_count;
    Track track;
    u8 unknown_430[0x3C];
    Motions *motions[1];
} Model;

typedef struct Mapping {
    s32 unknown_00;
    Motions *motions[1];
} Mapping;

typedef struct Settings {
    s32 id;
    f32 scale;
    f32 speed;
} Settings;

typedef struct Source {
    s32 has_settings;
    void *resource;
    Settings *settings;
    s32 unknown_0C;
} Source;

typedef struct Element {
    s32 model_count;
    s32 mapping_count;
    void *resource;
    Source *models;
    Source *mappings;
} Element;

typedef struct Moving {
    void *object;
    f32 time;
    s32 slot;
    s32 length;
    s32 id;
    f32 scale;
    s32 is_active;
    f32 speed;
} Moving;

typedef struct Extra {
    s32 unknown_00;
    s32 unknown_04;
    f32 scale;
    s32 unknown_0C;
} Extra;

typedef struct Planet {
    Element *element;
    void *descriptor;
    Moving *model;
    Moving *mapping;
    Extra *extra;
} Planet;

extern const char D_00420F08[];
extern void *initialize_resource_descriptor(void *, s32);
extern void *allocate_pool_block(s32, s32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void *create_motion_object(void *, s32, s32);
extern void populate_object_resource_match_indices(void *, s32, void *);
extern void initialize_resource_mapping_storage(void *, void *);
extern void populate_resource_mapping_matches(void *, s32, void *);

static inline void select_motion(Model *model, s32 key)
{
    Track *track = &model->track;
    s32 i;

    if (track->key != key) {
        for (i = 0; i < model->joint_count; i++) {
            track->joints[i].cached[0] = -1;
            track->joints[i].cached[1] = -1;
            track->joints[i].cached[2] = -1;
        }
        track->limit = -1.0f;
    }
    track->key = key;
}

static inline s32 get_model_length(Model *model)
{
    return model->motions[0] != 0 ? model->motions[0]->length : -1;
}

static inline s32 get_mapping_length(Mapping *mapping)
{
    return mapping->motions[0] != 0 ? mapping->motions[0]->length : 0;
}

/* Makes the moving parts of a planet: a model, a mapping and one more small record. */
void initialize_planet_element_record(Element *element, Planet *planet)
{
    s32 i;

    planet->element = element;
    planet->descriptor = initialize_resource_descriptor(element->resource, 0);
    if (element->model_count > 0) {
        Moving *moving;

        planet->model = allocate_pool_block(sizeof(Moving), 0, D_00420F08, 0x689);
        memset(planet->model, 0, sizeof(Moving));
        moving = planet->model;
        moving->object = create_motion_object(planet->descriptor, 0, 0);
        for (i = 0; i < element->model_count; i++)
            populate_object_resource_match_indices(moving->object, i, element->models[i].resource);
        moving->is_active = 1;
        moving->length = get_model_length(moving->object);
        if (element->models->has_settings > 0) {
            moving->speed = element->models->settings->speed;
            moving->scale = element->models->settings->scale;
            moving->id = element->models->settings->id;
        } else {
            moving->speed = 1.0f;
            moving->scale = 1.0f;
        }
        select_motion(moving->object, ((moving->slot + 1) << 16) | moving->id);
        ((Model *)moving->object)->track.time = moving->time;
    }
    if (element->mapping_count > 0) {
        Moving *moving;

        planet->mapping = allocate_pool_block(sizeof(Moving), 0, D_00420F08, 0x6AD);
        memset(planet->mapping, 0, sizeof(Moving));
        moving = planet->mapping;
        moving->object = allocate_pool_block(0x2044, 0, D_00420F08, 0x6B2);
        initialize_resource_mapping_storage(moving->object, planet->descriptor);
        for (i = 0; i < element->mapping_count; i++)
            populate_resource_mapping_matches(moving->object, i, element->mappings[i].resource);
        moving->is_active = 1;
        moving->length = get_mapping_length(moving->object);
        if (element->mappings->has_settings > 0)
            moving->scale = element->mappings->settings->scale;
        else
            moving->scale = 1.0f;
    }
    planet->extra = allocate_pool_block(sizeof(Extra), 0, D_00420F08, 0x6C7);
    memset(planet->extra, 0, sizeof(Extra));
    planet->extra->scale = 1.0f;
}
