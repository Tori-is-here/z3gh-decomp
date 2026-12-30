#include "m2c_prelude.h"
#include "vu_inline.h"

void save_vu_matrix_and_load_optional(const void *);
void scale_vector4(f32,f32 *,const f32 *);
typedef struct MotionQuaternion MotionQuaternion;
typedef struct MotionVector4 MotionVector4;
void write_motion_matrix_from_quaternion(f32 *, const MotionQuaternion *, const MotionVector4 *);
typedef struct { f32 v[4]; } V4 __attribute__((aligned(16)));
extern s32 g_mode_vu_render_state_context_003A7000[];
extern f32 D_004D346C[];

void func_002057E0(u8 *arg0, u8 *arg1, u8 *arg2)
{
    V4 scaled;
    V4 vec;
    f32 dt;
    const u8 *input = arg1;
    dt = *D_004D346C;
    {
        u8 *dst = (u8 *)vec.v;
        const u8 *src = input + 0x30;
        vu_copy(dst, (void *)src);
    }
    if (((s32)(*((s32 *)(input + 8)) & 2)) != 0) {
        save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
        write_motion_matrix_from_quaternion(0, (const MotionQuaternion *)(arg0 + 0x20), 0);
        {
            u8 *dst = (u8 *)vec.v;
            u8 *src = (u8 *)vec.v;
            vu_transform_direction(dst, src);
            vu_restore_transform();
        }
    }
    scale_vector4(0.5f * (dt * (*((const f32 *)(input + 0x40)) * dt)), scaled.v, vec.v);
    {
        u8 *dst = arg2 + 0x10;
        u8 *src = (u8 *)scaled.v;
        vu_add(dst, dst, src);
    }
    scale_vector4(*((const f32 *)(input + 0x40)) * dt, scaled.v, vec.v);
    {
        u8 *dst = arg2 + 0x20;
        u8 *src = (u8 *)scaled.v;
        vu_add(dst, dst, src);
    }
}
