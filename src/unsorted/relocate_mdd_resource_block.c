#include "m2c_prelude.h"
#define RELOCATE(pointer) ((pointer) = (void *)(base + (s32)(pointer)))

typedef struct Image {
    s32 unknown_00;
    void *pixels;
    void *colors;
    s32 unknown_0C;
} Image;

typedef struct Textures {
    s32 image_count;
    s32 palette_count;
    void *data;
    Image *images;
    Image *palettes;
} Textures;

typedef struct Curve {
    void *arrays[5];
    u8 unknown_14[0xC];
} Curve;

typedef struct Track {
    void *arrays[8];
    u8 unknown_20[0x10];
} Track;

typedef struct Model {
    u8 unknown_00[0x90];
    s32 texture_count;
    s32 first_curve_count;
    s32 first_track_count;
    s32 second_curve_count;
    s32 second_track_count;
    void *data;
    Textures **textures;
    Curve *first_curves;
    Track *first_tracks;
    Curve *second_curves;
    Track *second_tracks;
    void *first_node;
    void *unknown_C0;
    void *second_node;
    void *unknown_C8;
    void *third_node;
    void *unknown_D0;
    s32 part_count;
    void **parts;
} Model;

typedef struct Block {
    s32 unknown_00;
    s32 model_count;
    s32 texture_count;
    s32 curve_count;
    s32 track_count;
    u8 unknown_14[8];
    void *data;
    Model **models;
    Textures **textures;
    Curve *curves;
    Track *tracks;
    void *extra;
} Block;

extern void *dispatch_registered_resource_format(void *);
extern void relocate_mdd_resource_node(void *, s32);

static inline void relocate_textures(Textures **slot, s32 base)
{
    Textures *textures;
    s32 i;
    RELOCATE(*slot);
    textures = *slot;
    RELOCATE(textures->data);
    dispatch_registered_resource_format(textures->data);
    if (textures->images != 0) {
        Image *image;
        RELOCATE(textures->images);
        image = textures->images;
        for (i = 0; i < textures->image_count; i++) {
            RELOCATE(image->pixels);
            dispatch_registered_resource_format(image->pixels);
            RELOCATE(image->colors);
            image++;
        }
    }
    if (textures->palettes != 0) {
        Image *image;
        RELOCATE(textures->palettes);
        image = textures->palettes;
        for (i = 0; i < textures->palette_count; i++) {
            RELOCATE(image->pixels);
            dispatch_registered_resource_format(image->pixels);
            RELOCATE(image->colors);
            image++;
        }
    }
}

/* Turns the offsets inside a loaded model file into addresses and registers its textures. */
void relocate_mdd_resource_block(void *data)
{
    s32 base = (s32)data;
    Block *block = data;
    s32 i;
    s32 j;
    if (block->data != 0) {
        void *entry = (void *)(base + (s32)block->data);
        block->data = entry;
        dispatch_registered_resource_format(entry);
    }
    if (block->models != 0) {
        Model **slot = RELOCATE(block->models);
        for (i = 0; i < block->model_count; i++, slot++) {
            RELOCATE(*slot);
            {
                Model *model = *slot;
                if (model->data != 0) {
                    RELOCATE(model->data);
                    dispatch_registered_resource_format(model->data);
                }
                if (model->textures != 0) {
                    Textures **slot;
                    RELOCATE(model->textures);
                    slot = model->textures;
                    for (j = 0; j < model->texture_count; j++, slot++)
                        relocate_textures(slot, base);
                }
                if (model->first_curves != 0) {
                    RELOCATE(model->first_curves);
                    for (j = 0; j < model->first_curve_count; j++) {
                        RELOCATE(model->first_curves[j].arrays[0]);
                        RELOCATE(model->first_curves[j].arrays[1]);
                        RELOCATE(model->first_curves[j].arrays[2]);
                        RELOCATE(model->first_curves[j].arrays[3]);
                        RELOCATE(model->first_curves[j].arrays[4]);
                    }
                }
                if (model->first_tracks != 0) {
                    RELOCATE(model->first_tracks);
                    for (j = 0; j < model->first_track_count; j++) {
                        RELOCATE(model->first_tracks[j].arrays[0]);
                        RELOCATE(model->first_tracks[j].arrays[1]);
                        RELOCATE(model->first_tracks[j].arrays[2]);
                        RELOCATE(model->first_tracks[j].arrays[3]);
                        RELOCATE(model->first_tracks[j].arrays[4]);
                        RELOCATE(model->first_tracks[j].arrays[5]);
                        RELOCATE(model->first_tracks[j].arrays[6]);
                        RELOCATE(model->first_tracks[j].arrays[7]);
                    }
                }
                if (model->second_curves != 0) {
                    RELOCATE(model->second_curves);
                    for (j = 0; j < model->second_curve_count; j++) {
                        RELOCATE(model->second_curves[j].arrays[0]);
                        RELOCATE(model->second_curves[j].arrays[1]);
                        RELOCATE(model->second_curves[j].arrays[2]);
                        RELOCATE(model->second_curves[j].arrays[3]);
                        RELOCATE(model->second_curves[j].arrays[4]);
                    }
                }
                if (model->second_tracks != 0) {
                    RELOCATE(model->second_tracks);
                    for (j = 0; j < model->second_track_count; j++) {
                        RELOCATE(model->second_tracks[j].arrays[0]);
                        RELOCATE(model->second_tracks[j].arrays[1]);
                        RELOCATE(model->second_tracks[j].arrays[2]);
                        RELOCATE(model->second_tracks[j].arrays[3]);
                        RELOCATE(model->second_tracks[j].arrays[4]);
                        RELOCATE(model->second_tracks[j].arrays[5]);
                        RELOCATE(model->second_tracks[j].arrays[6]);
                        RELOCATE(model->second_tracks[j].arrays[7]);
                    }
                }
                if (model->first_node != 0) {
                    RELOCATE(model->first_node);
                    relocate_mdd_resource_node(model->first_node, base);
                }
                if (model->unknown_C0 != 0)
                    RELOCATE(model->unknown_C0);
                if (model->second_node != 0) {
                    RELOCATE(model->second_node);
                    relocate_mdd_resource_node(model->second_node, base);
                }
                if (model->unknown_C8 != 0)
                    RELOCATE(model->unknown_C8);
                if (model->third_node != 0) {
                    RELOCATE(model->third_node);
                    relocate_mdd_resource_node(model->third_node, base);
                }
                if (model->unknown_D0 != 0)
                    RELOCATE(model->unknown_D0);
                if (model->parts != 0) {
                    RELOCATE(model->parts);
                    for (j = 0; j < model->part_count; j++) {
                        RELOCATE(model->parts[j]);
                        dispatch_registered_resource_format(model->parts[j]);
                    }
                }
            }
        }
    }
    if (block->textures != 0) {
        Textures **slot = RELOCATE(block->textures);
        for (i = 0; i < block->texture_count; i++, slot++) {
            Textures *textures;
            RELOCATE(*slot);
            textures = *slot;
            RELOCATE(textures->data);
            dispatch_registered_resource_format(textures->data);
            if (textures->images != 0) {
                Image *image;
                RELOCATE(textures->images);
                image = textures->images;
                for (j = 0; j < textures->image_count; j++) {
                    RELOCATE(image->pixels);
                    dispatch_registered_resource_format(image->pixels);
                    RELOCATE(image->colors);
                    image++;
                }
            }
            if (textures->palettes != 0) {
                Image *image;
                RELOCATE(textures->palettes);
                image = textures->palettes;
                for (j = 0; j < textures->palette_count; j++) {
                    RELOCATE(image->pixels);
                    dispatch_registered_resource_format(image->pixels);
                    RELOCATE(image->colors);
                    image++;
                }
            }
        }
    }
    if (block->curves != 0) {
        block->curves = (void *)((s32)block->curves + base);
        for (i = 0; i < block->curve_count; i++) {
            RELOCATE(block->curves[i].arrays[0]);
            RELOCATE(block->curves[i].arrays[1]);
            RELOCATE(block->curves[i].arrays[2]);
            RELOCATE(block->curves[i].arrays[3]);
            RELOCATE(block->curves[i].arrays[4]);
        }
    }
    if (block->tracks != 0) {
        block->tracks = (void *)((s32)block->tracks + base);
        for (i = 0; i < block->track_count; i++) {
            RELOCATE(block->tracks[i].arrays[0]);
            RELOCATE(block->tracks[i].arrays[1]);
            RELOCATE(block->tracks[i].arrays[2]);
            RELOCATE(block->tracks[i].arrays[3]);
            RELOCATE(block->tracks[i].arrays[4]);
            RELOCATE(block->tracks[i].arrays[5]);
            RELOCATE(block->tracks[i].arrays[6]);
            RELOCATE(block->tracks[i].arrays[7]);
        }
    }
    if (block->extra != 0)
        RELOCATE(block->extra);
}
