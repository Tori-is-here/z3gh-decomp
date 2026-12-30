#include "m2c_prelude.h"
#include "vu_inline.h"
typedef union Vector { f32 v[4]; u128 quad; } Vector;
typedef struct ResourceRenderFields {
    u8 pad[0x20]; const void *resource; u8 unknown[4]; s32 selector;
} ResourceRenderFields;
extern void func_0020C300(void);
extern void func_0020C410(void *);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern s32 pop_vu_register_states(u32);
extern s32 push_vu_register_state(const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32,f32 *,const f32 *);
extern void set_resource_translation_context(const void *,s32);
extern s32 D_00427EB8;
extern u8 *D_00428160;
void func_002182D0(u8 *arg)
{
    u8 *fields = arg + 0x20;
    f32 midpoint[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    s16 actor_index = *((s16 *)(arg + 0x1C));
    u8 *actor = (u8 *)(D_00428160 + actor_index * 0x2030 + 0x830u);
    if (*((u8 **)(arg + 0x10))) {
        D_00427EB8 = 0;
        {
            const void *context = *((void **)(fields + 0x20));
            if (context)
                set_resource_translation_context(context, *((s32 *)(fields + 0x28)));
        }
        push_vu_register_state(0);
        {
            u8 *out;
            u8 *first;
            u8 *peer = *((u8 **)(actor + 0x1354));
            f32 half;
            u32 half_bits;
            u8 *second;
            out = (u8 *)(&midpoint);
            first = actor + 0x650;
            second = peer + 0x650;
            half = 0.5f;
            asm volatile {
                lqc2 vf1,0(first)
                lqc2 vf2,0(second)
                mfc1 half_bits,half
                qmtc2 half_bits,vf3
                vsub.xyz vf2,vf2,vf1
                vaddax.xyz acc,vf1,vf0x
                vmaddx.xyz vf1,vf2,vf3x
                sqc2 vf1,0(out)
            }
        }
        {
            u8 *out = (u8 *)(&delta);
            u8 *mid = (u8 *)(&midpoint);
            u8 *camera = *((u8 **)(D_00428160 + 0x264));
            vu_subtract(out, camera, mid);
        }
        scale_normalize_xyz_copy_and_return_length(-100.0f, delta, delta);
        {
            u8 *out = (u8 *)(&midpoint);
            u8 *mid = (u8 *)(&midpoint);
            u8 *direction = (u8 *)(&delta);
            vu_add(out, mid, direction);
        }
        {
            u8 *matrix = D_00428160 + 0x60;
            vu_load_transform(matrix);
        }
        {
            u8 *camera = *((u8 **)(D_00428160 + 0x264));
            u8 *out = (u8 *)(&offset);
            u8 *mid = (u8 *)(&midpoint);
            vu_subtract(out, camera, mid);
        }
        func_0020C410(&offset);
        copy_vu_matrix_stack_top_or_load(0);
        {
            u8 *mid = (u8 *)(&midpoint);
            vu_translate(mid);
        }
        dispatch_descriptor_record_phase_callbacks(*((u8 **)(arg + 0x10)));
        func_0020C300();
        pop_vu_register_states(1);
    }
}
