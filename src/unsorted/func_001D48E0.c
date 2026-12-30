#include "m2c_prelude.h"
#include <stddef.h>
#include "vu_inline.h"

typedef union { u128 aligned; f32 lane[4]; } RigPoint;
typedef struct { RigPoint col[4]; } RigMatrix;
typedef struct {
    u8 pad00[0x48];
    s16 index;
} RigBone;
typedef struct {
    u8 pad00[0x40];
    RigBone *bone;
} RigNodeResource;
typedef struct RigNode RigNode;
struct RigNode {
    RigMatrix world;
    RigMatrix local;
    u8 pad80[0xA0];
    RigNode *previous;
    RigNode *next;
    RigNodeResource *resource;
};
typedef struct {
    u8 pad00[0x408];
    u32 matrix_address;
} RigMotion;
typedef struct {
    RigPoint point;
    u8 pad10[0x20 - sizeof(RigPoint)];
} RigSample;
typedef struct {
    u8 pad00[0x1E];
    s16 count;
    u8 pad20[0x60];
    RigSample samples[];
} RigSettings;
typedef struct {
    RigMotion *motion;
    RigNode *node;
    u8 pad08[4];
    RigSettings *settings;
    RigPoint positions[8];
    s16 matrix_indices[8];
} RigDriver;

extern RigDriver * D_00428184;
extern RigSettings * D_00428188;
extern RigNode * D_0042818C;
extern RigNodeResource * D_00428190;
extern RigMotion * D_004281A0;
extern RigMatrix * D_004281A4;
extern RigMatrix * D_004281A8;
extern RigMatrix *D_004279A0;
extern RigMatrix *D_004279B0;
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void func_001D4280(void);

void func_001D48E0(void *context)
{
    RigDriver *driver = context;
    RigDriver *render;
    RigSettings *settings;
    RigMotion *motion;
    const RigPoint *sample;
    s32 i;
    D_00428184 = driver;
    i = 0;
    {
        RigSettings *settings_input = driver->settings;
        RigMotion *motion_input;
        RigNode *node_input;
        render = D_00428184;
        D_00428188 = settings_input;
        motion_input = driver->motion;
        settings = D_00428188;
        D_004281A0 = motion_input;
        node_input = driver->node;
        motion = D_004281A0;
        D_0042818C = node_input;
    }
    while (i < settings->count) {
        RigPoint *position;
        sample = &settings->samples[i].point;
        save_vu_matrix_and_load_optional(NULL);
        transform_vectors_with_vu_matrix(
            (const void *)(motion->matrix_address + render->matrix_indices[i] * sizeof(RigMatrix)));
        position = (RigPoint *)(((u8 *)render) + i * 0x10 + 0x10);
        asm volatile {
            lqc2 vf1, 0(sample)
            vmulax.xyzw ACC, vf28, vf1
            vmadday.xyzw ACC, vf29, vf1
            vmaddaz.xyzw ACC, vf30, vf1
            vmaddw.xyzw vf1, vf31, vf0
            sqc2 vf1, 0(position)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        ++i;
    }

    do {
        RigNode *node;
        D_00428190 = D_0042818C->resource;
        D_004281A4 = &D_0042818C->local;
        D_004281A8 = (RigMatrix *)(((u32)D_0042818C->next) + 0x40u);
        if (D_0042818C->previous != NULL) {
            RigMatrix *destination;
            const RigMatrix *source;
            source = D_004279A0;
            destination = D_004279B0;
            asm volatile {
                lqc2 vf1, 0(source)
                lqc2 vf2, 0x10(source)
                lqc2 vf3, 0x20(source)
                lqc2 vf4, 0x30(source)
                sqc2 vf1, 0(destination)
                sqc2 vf2, 0x10(destination)
                sqc2 vf3, 0x20(destination)
                sqc2 vf4, 0x30(destination)
            }
        } else {
            RigMatrix *destination;
            save_vu_matrix_and_load_optional(NULL);
            transform_vectors_with_vu_matrix(
                (const void *)(D_004281A0->matrix_address + D_00428190->bone->index * sizeof(RigMatrix)));
            vu_store_transform(D_004279B0);
            vu_restore_transform();
        }
        func_001D4280();
        D_0042818C = D_0042818C->next;
    } while (D_0042818C);
}
