#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Stage { u8 unknown_0000[0x11C0]; Vector position; s32 angle; } Stage;
typedef struct State { Stage *stage; s32 unknown_04[23]; s32 yaw, pitch, roll; s32 unknown_6C[4]; Vector offset, distance, eye, model_matrix[4], view_matrix[4]; } State;
extern State D_0055ECC4;
extern u8 *g_mode_reset_word_00428454;
extern Vector D_0055ED40, D_0055ED50, D_0055ED60;
extern u8 D_0055ED70[], D_0055EDB0[];
extern Stage *D_0055ECC4x[];
extern s32 D_0055ED24[], D_0055ED28[], D_0055ED2C[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void func_0013C280(s32);
extern void func_0013C300(s32);
extern void func_0013C200(s32);
extern void func_0013BFB0(s32);
extern void initialize_identity_matrix(void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
#define STAGE (D_0055ECC4.stage)
static inline void stage_to_world(void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
    }
    {
        void *b = &STAGE->position;
        asm volatile {
            lqc2 vf2, 0(b)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
}
static inline void transform_point(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(dst)
    }
}
static inline void translate_back(void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vsub.xyzw vf1, vf0, vf1
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf31, vf31, vf0w
    }
}
static inline void wrap(f32 *value, f32 limit, f32 size)
{
    if (*value < -limit)
        *value += size;
    else if (*value > limit)
        *value -= size;
}
static inline void wrap_position(f32 *position)
{
    f32 width = *(s8 *)(g_mode_reset_word_00428454 + 0x1AE0);
    f32 size = 4000.0f * width;
    f32 limit = 2000.0f * width;
    wrap(&position[0], limit, size);
    wrap(&position[2], limit, size);
}
void func_00298270(void)
{
    Vector offset;
    f32 position[4];
    push_vu_register_state(0);
    func_0013C280(*D_0055ED28);
    transform_point(&D_0055ED40, position);
    func_0013C300(*D_0055ED24);
    vu_transform_point(&offset, &D_0055ED50);
    vu_add(position, position, &offset);
    func_0013C300(STAGE->angle + *D_0055ED24);
    stage_to_world(&offset, position);
    wrap_position(&offset.x);
    D_0055ED60 = offset;
    initialize_identity_matrix(0);
    func_0013C200(*D_0055ED2C);
    func_0013BFB0(-*D_0055ED28);
    translate_back(position);
    rotate_loaded_vu_matrix_pair_about_y(*D_0055ED24 - STAGE->angle);
    translate_back(&STAGE->position);
    vu_store_transform(D_0055EDB0);
    initialize_identity_matrix(0);
    func_0013C200(*D_0055ED2C);
    func_0013BFB0(-*D_0055ED28);
    translate_back(position);
    rotate_loaded_vu_matrix_pair_about_y(*D_0055ED24);
    vu_store_transform(D_0055ED70);
    pop_vu_register_states(1);
}
