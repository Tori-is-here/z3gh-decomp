#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Transform {
    Vector unknown_00;
    Vector position;
    u8 unknown_20[0x1C];
    s32 unknown_3C;
    u8 unknown_40[0x10];
} Transform;

typedef struct Factory {
    u8 unknown_00[0x10];
    s32 count;
    Transform *transforms;
    u8 unknown_18[4];
    char (*names)[0x20];
} Factory;

typedef struct Resource {
    u8 unknown_00[0x1C];
    Factory **factories;
} Resource;

typedef struct Work {
    u8 unknown_00[0x50];
    void *data;
} Work;

typedef struct Request {
    u8 unknown_00[0x40];
    Work *work;
} Request;

typedef struct Descriptor {
    s32 unknown_00;
    s32 count;

    struct {
        s32 texture;
        s32 unknown_04;
    } items[1];
} Descriptor;

typedef struct Node {
    u8 unknown_00[0x30];
    s32 cached[3];
    u32 unknown_3C;
} Node;

typedef struct Clip {
    u8 unknown_00[8];
    s32 length;
    s32 unknown_0C;
} Clip;

typedef struct ClipSet {
    u8 unknown_00[0x14];
    Clip *clips;
} ClipSet;

typedef struct Sampling {
    s32 motion;
    u32 unknown_04;
    f32 time;
    f32 previous_time;
    Node *nodes;
} Sampling;

typedef struct Object {
    u8 unknown_000[0x418];
    s32 node_count;
    Sampling sampling;
    u8 unknown_430[0x38];
    ClipSet *clip_sets[1];
} Object;

typedef struct Track {
    s32 motion;
    f32 length;
    s32 unknown_08;
    s32 unknown_0C;
} Track;

typedef struct Part {
    struct Part *next;
    struct Part **previous;
    s32 unknown_08;
    s32 flags;
    s32 texture;
    s32 effect;
    Transform *geometry;
    void *transform;
    Object *object;
    u8 unknown_24[12];
    Vector position;
    char *name;
    u8 unknown_44[12];
} Part;

typedef struct Cell {
    Vector position;
    f32 radius;
    Transform *geometry;
    s32 is_drawn;
    s32 unknown_1C;
    Part *parts;
    u8 unknown_24[0x4C];
    char *name;
    u8 unknown_74[12];
} Cell;

typedef struct Scene {
    Request *requests[60];
    Work *works[60];
    u8 unknown_01E0[12];
    Resource *resources[17];
    Descriptor *descriptors[17];
    void *textures[17];
    void *motions[13];
    void *effects[13];
    Object *objects[13];
    Track tracks[13];
    u8 unknown_0424[12];
    Part parts[72];
    s32 is_loaded;
    u8 unknown_1AB4[0x2C];
    s8 size;
    u8 unknown_1AE1[15];
    Cell cells[6][6];
} Scene;

extern Scene *g_mode_reset_word_00428454;
extern char D_004230D0[];
extern void apply_effect_template_mask_to_current_block(void);
extern Object *create_motion_object(void *, u32, void *);
extern void dispatch_registered_resource_format(void *);
extern s32 find_motion_factory_entry(const Factory *, const char *);
extern void initialize_effect_template_records_for_mask(u32);
extern Descriptor *initialize_resource_descriptor(void *, void *);
extern void populate_object_resource_match_indices(void *, u32, void *);
extern s32 printf_00126A60(const char *, ...);
extern void release_file_request(Request *, s32);

static inline void set_motion(Object *object, s32 motion)
{
    Sampling *sampling = &object->sampling;
    s32 i;

    if (sampling->motion != motion) {
        for (i = 0; i < object->node_count; i++) {
            sampling->nodes[i].cached[0] = -1;
            sampling->nodes[i].cached[1] = -1;
            sampling->nodes[i].cached[2] = -1;
        }
        sampling->previous_time = -1.0f;
    }
    sampling->motion = motion;
}

static inline s32 get_length(Object *object, s32 motion)
{
    return object->clip_sets[motion >> 16]->clips[motion & 0xFFFF].length;
}

static inline void subtract(Vector *dst, Vector *a, Vector *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void link_part(Part *part, Part **list)
{
    part->next = *list;
    part->previous = list;
    *list = part;
    if (part->next != NULL)
        part->next->previous = &part->next;
}

static inline void set_position(Vector *position, f32 x, f32 y, f32 z, f32 w)
{
    position->x = x;
    position->y = y;
    position->z = z;
    position->w = w;
}

/* Sets up the story map after loading: its files, its models, and the cells of the ground and the scenery. */
void func_00295D50(void)
{
    char label[] = "A1";
    s32 i;
    s32 j;
    s32 file;
    Part *part;
    Track *track;
    Object **object;

    for (i = 0; i < 60; i++) {
        if (g_mode_reset_word_00428454->requests[i] != NULL) {
            g_mode_reset_word_00428454->works[i] = g_mode_reset_word_00428454->requests[i]->work;
            g_mode_reset_word_00428454->requests[i]->work = NULL;
            release_file_request(g_mode_reset_word_00428454->requests[i], 0);
            g_mode_reset_word_00428454->requests[i] = NULL;
            dispatch_registered_resource_format(g_mode_reset_word_00428454->works[i]->data);
        }
    }

    g_mode_reset_word_00428454->resources[0] = g_mode_reset_word_00428454->works[0]->data;
    g_mode_reset_word_00428454->textures[0] = g_mode_reset_word_00428454->works[1]->data;
    g_mode_reset_word_00428454->resources[1] = g_mode_reset_word_00428454->works[2]->data;
    g_mode_reset_word_00428454->textures[1] = g_mode_reset_word_00428454->works[3]->data;
    g_mode_reset_word_00428454->resources[2] = g_mode_reset_word_00428454->works[4]->data;
    g_mode_reset_word_00428454->textures[2] = g_mode_reset_word_00428454->works[5]->data;
    g_mode_reset_word_00428454->resources[3] = g_mode_reset_word_00428454->works[6]->data;
    g_mode_reset_word_00428454->textures[3] = g_mode_reset_word_00428454->works[7]->data;
    file = 8;
    for (i = 0; i < 5; i++, file += 4) {
        if (g_mode_reset_word_00428454->works[file] != NULL) {
            g_mode_reset_word_00428454->resources[4 + i] = g_mode_reset_word_00428454->works[file]->data;
            g_mode_reset_word_00428454->textures[4 + i] = g_mode_reset_word_00428454->works[file + 1]->data;
            if (g_mode_reset_word_00428454->works[file + 2] != NULL)
                g_mode_reset_word_00428454->motions[i] = g_mode_reset_word_00428454->works[file + 2]->data;
            if (g_mode_reset_word_00428454->works[file + 3] != NULL)
                g_mode_reset_word_00428454->effects[i] = g_mode_reset_word_00428454->works[file + 3]->data;
        }
    }
    file = 28;
    for (i = 0; i < 8; i++, file += 4) {
        if (g_mode_reset_word_00428454->works[file] != NULL) {
            g_mode_reset_word_00428454->resources[9 + i] = g_mode_reset_word_00428454->works[file]->data;
            g_mode_reset_word_00428454->textures[9 + i] = g_mode_reset_word_00428454->works[file + 1]->data;
            g_mode_reset_word_00428454->motions[5 + i] = g_mode_reset_word_00428454->works[file + 2]->data;
            if (g_mode_reset_word_00428454->works[file + 3] != NULL)
                g_mode_reset_word_00428454->effects[5 + i] =
                    g_mode_reset_word_00428454->works[file + 3]->data;
        }
    }

    g_mode_reset_word_00428454->descriptors[0] =
        initialize_resource_descriptor(g_mode_reset_word_00428454->resources[0], NULL);
    g_mode_reset_word_00428454->descriptors[1] =
        initialize_resource_descriptor(g_mode_reset_word_00428454->resources[1], NULL);
    for (i = 0; i < 5; i++) {
        if (g_mode_reset_word_00428454->resources[4 + i] != NULL) {
            g_mode_reset_word_00428454->descriptors[4 + i] =
                initialize_resource_descriptor(g_mode_reset_word_00428454->resources[4 + i], NULL);
            if (i < 3) {
                for (j = 0; j < g_mode_reset_word_00428454->descriptors[4 + i]->count; j++)
                    g_mode_reset_word_00428454->descriptors[4 + i]->items[j].texture = i;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (g_mode_reset_word_00428454->resources[9 + i] != NULL)
            g_mode_reset_word_00428454->descriptors[9 + i] =
                initialize_resource_descriptor(g_mode_reset_word_00428454->resources[9 + i], NULL);
    }

    for (i = 0; i < 5; i++) {
        track = &g_mode_reset_word_00428454->tracks[i];

        track->unknown_0C = 0;
        if (g_mode_reset_word_00428454->motions[i] != NULL) {
            g_mode_reset_word_00428454->objects[i] =
                create_motion_object(g_mode_reset_word_00428454->descriptors[4 + i], 0, NULL);
            populate_object_resource_match_indices(g_mode_reset_word_00428454->objects[i], 0,
                                                   g_mode_reset_word_00428454->motions[i]);
            set_motion(g_mode_reset_word_00428454->objects[i], track->motion);
            track->length = get_length(g_mode_reset_word_00428454->objects[i], track->motion);
            track->unknown_08 = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        track = &g_mode_reset_word_00428454->tracks[5 + i];

        track->unknown_0C = 0;
        if (g_mode_reset_word_00428454->motions[5 + i] != NULL) {
            g_mode_reset_word_00428454->objects[5 + i] =
                create_motion_object(g_mode_reset_word_00428454->descriptors[9 + i], 0, NULL);
            populate_object_resource_match_indices(g_mode_reset_word_00428454->objects[5 + i], 0,
                                                   g_mode_reset_word_00428454->motions[5 + i]);
            set_motion(g_mode_reset_word_00428454->objects[5 + i], track->motion);
            track->length = get_length(g_mode_reset_word_00428454->objects[5 + i], track->motion);
            track->unknown_08 = 0;
        }
    }

    {
        s32 size = g_mode_reset_word_00428454->size;
        Cell *cell = g_mode_reset_word_00428454->cells[0];
        Factory *factory = g_mode_reset_word_00428454->resources[2]->factories[0];

        for (i = 0; i < size; i++) {
            for (j = 0; j < size; j++) {
                s32 index = find_motion_factory_entry(factory, label);

                if (index != -1) {
                    Transform *transform = &factory->transforms[index];

                    cell->geometry = transform;
                    cell->position.x = transform->position.x;
                    cell->position.y = 0.0f;
                    cell->position.z = transform->position.z;
                    cell->position.w = 1.0f;
                    transform->position.x = 0.0f;
                    transform->position.z = 0.0f;
                    transform->unknown_3C = 0;
                    cell->radius = 2828.4f;
                    cell->name = factory->names[index];
                } else {
                    printf_00126A60(D_004230D0, label);
                }
                label[0]++;
                cell++;
            }
            label[0] = 'A';
            label[1]++;
            cell += 6 - size;
        }
    }

    {
        s32 i;
        Factory *factory = g_mode_reset_word_00428454->resources[3]->factories[0];

        part = g_mode_reset_word_00428454->parts;
        for (i = 0; i < factory->count; i++) {
            s32 column = factory->names[i][0] - 'A';
            s32 row = factory->names[i][1] - '1';

            if (column >= 0 && column < 6 && row >= 0 && row < 6) {
                Cell *cell = &g_mode_reset_word_00428454->cells[row][column];
                Transform *transform;

                link_part(part, &cell->parts);
                transform = &factory->transforms[i];
                transform->unknown_3C = 0;
                subtract(&transform->position, &transform->position, &cell->position);
                part->unknown_08 = -1;
                part->texture = 3;
                part->effect = -1;
                part->geometry = transform;
                part->transform = NULL;
                part->object = NULL;
                set_position(&part->position, 0.0f, 0.0f, 0.0f, 1.0f);
                part->name = factory->names[i] + 3;
                part++;
            }
        }
    }

    {
        s32 i;

        object = &g_mode_reset_word_00428454->objects[5];
        for (i = 0; i < 8; i++, object++) {
            if (*object != NULL) {
                Factory *factory = g_mode_reset_word_00428454->resources[9 + i]->factories[0];
                char *name = factory->names[0];
                s32 column = name[0] - 'A';
                s32 row = name[1] - '1';

                if (column >= 0 && column < 6 && row >= 0 && row < 6) {
                    Cell *cell = &g_mode_reset_word_00428454->cells[row][column];
                    Transform *transform;

                    link_part(part, &cell->parts);
                    transform = factory->transforms;
                    subtract(&transform->position, &transform->position, &cell->position);
                    part->unknown_08 = -1;
                    part->texture = 9 + i;
                    if (g_mode_reset_word_00428454->effects[5 + i] != NULL)
                        part->effect = 5 + i;
                    else
                        part->effect = -1;
                    part->geometry = NULL;
                    part->transform = NULL;
                    part->object = *object;
                    set_position(&part->position, 0.0f, 0.0f, 0.0f, 1.0f);
                    part->name = factory->names[0] + 3;
                    part++;
                }
            }
        }
    }
    initialize_effect_template_records_for_mask(0xFFFF);
    apply_effect_template_mask_to_current_block();
    g_mode_reset_word_00428454->is_loaded = 1;
}
