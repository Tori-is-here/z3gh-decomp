#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct Light {
    Vector position;
    Vector direction;
    Vector color;
    u16 kind;
    u16 flags;
    f32 fade_start;
    f32 fade_end;
    s32 unknown_3C;
    f32 priority;
    f32 intensity;
    struct Light *next;
    struct Light *previous;
} Light;

typedef struct LightBlock {
    Vector directions[3];
    Vector origin;
    Vector colors[3];
    Vector ambient;
} LightBlock;

extern Light *D_00427F2C;
extern Vector D_00434750[];
extern void *memset(void *, s32, u32);
extern s32 update_transform_record_selection(Light *, Vector *);
extern f32 normalize_vector3_in_place(void *);
extern void scale_vector4(void *, void *, f32);

static inline void subtract_vector(Vector *dst, Vector *a, Vector *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

void build_transform_scene_matrix_vectors(void *output, void *query, s32 filter)
{
    Light *selected[3];
    Vector direction;
    f32 length;
    s32 mask;
    s32 index;
    Light *light;
    LightBlock *block;
    Vector *position;
    s32 i;
    s32 j;

    block = output;
    position = query;
    mask = filter;
    light = D_00427F2C;
    memset(selected, 0, sizeof(selected));
    while (light != NULL) {
        if ((u16)mask != 0 && (light->flags & 0xFF00) && !(light->flags & (u16)mask)) {
            light = light->previous;
            continue;
        }
        if (update_transform_record_selection(light, position)) {
            for (i = 0; i < 3; i++) {
                if (selected[i] == NULL) {
                    selected[i] = light;
                    break;
                }
                if (selected[i]->priority < light->priority) {
                    for (j = 1; j >= i; j--)
                        selected[j + 1] = selected[j];
                    selected[i] = light;
                    break;
                }
            }
        }
        light = light->previous;
    }
    for (index = 0; index < 3; index++) {
        light = selected[index];
        if (light == NULL) {
            block->colors[index].x = 0.0f;
            block->colors[index].y = 0.0f;
            block->colors[index].z = 0.0f;
            block->colors[index].w = 1.0f;
            block->colors[index].w = 0.0f;
        } else {
            switch (light->kind) {
            case 0: {
                Vector *dst = &block->directions[index];
                Vector *src = &light->direction;

                asm volatile {
                    lqc2 vf1, 0(src)
                    sqc2 vf1, 0(dst)
                }
                break;
            }
            case 1:
                subtract_vector(&direction, position, &light->position);
                length = normalize_vector3_in_place(&direction);
                if (length) {
                    {
                        Vector *dst = &block->directions[index];
                        Vector *src = &direction;

                        asm volatile {
                            lqc2 vf1, 0(src)
                            sqc2 vf1, 0(dst)
                        }
                    }
                }
                break;
            }
            block->directions[index].w = 0.0f;
            {
                Vector *dst = &block->colors[index];
                Vector *src = &light->color;

                asm volatile {
                    lqc2 vf1, 0(src)
                    sqc2 vf1, 0(dst)
                }
            }
            scale_vector4(&block->colors[index], &block->colors[index], light->intensity);
            block->colors[index].w *= light->intensity;
        }
    }
    block->origin.w = 1.0f;
    block->origin.x = 0.0f;
    block->origin.y = 0.0f;
    block->origin.z = 0.0f;
    block->origin.w = 1.0f;
    {
        Vector *dst = &block->ambient;
        Vector *src = D_00434750;

        asm volatile {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(dst)
        }
    }
}
