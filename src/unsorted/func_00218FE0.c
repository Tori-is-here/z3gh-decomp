#include "m2c_prelude.h"
#include "resource_translation_context.h"
void func_0020C300(void);
void func_0020C410(const void *);
void func_002178D0(s32);
void dispatch_descriptor_record_phase_callbacks(void *);
void save_vu_matrix_and_load_optional(const void *);

extern u8 *D_004279D0;
extern u8 *D_004279D4;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 *g_render_data_base;
void func_00218FE0(void)
{
    u8 *scene;
    if (*(s8 *)(g_render_data_base + 0x89B5) == 1)
        return;
    scene = D_004279D4;
    if (*(void **)(scene + 0x1a0) || *(void **)(scene + 0x1a4))
    {
        save_vu_matrix_and_load_optional(g_render_data_base + 0x60);
        func_0020C410(*(void **)(g_render_data_base + 0x260));
        /* VU0 macro code */
        asm volatile {
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        scene = D_004279D4;
        if (*(void **)(scene + 0x1a0))
        {
            u8 *slots = scene + 0x188;
            u8 *actor = g_render_data_base + 0x830;
            u8 *position;
            if (*(void **)scene)
            {
                g_mode_render_context_reset_word_00427EB8 = 0;
                set_resource_translation_context(*(void **)scene, 0x03001000u);
            }
            save_vu_matrix_and_load_optional(0);
            position = actor + (*(u32 *)(slots + 0x10) * 16u) + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
            dispatch_descriptor_record_phase_callbacks(*(void **)(slots + 0x18));
            /* VU0 macro code */
            asm volatile {
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
            if (*(s32 *)(*(u8 **)(slots + 0x18) + 0x38) < 0)
                *(void **)(slots + 0x18) = 0;
        }
        scene = D_004279D4;
        if (*(void **)(scene + 0x1a4))
        {
            u8 *slots = scene + 0x188;
            u8 *actor = g_render_data_base + 0x2860;
            u8 *position;
            if (*(void **)scene)
            {
                g_mode_render_context_reset_word_00427EB8 = 0;
                set_resource_translation_context(*(void **)scene, 0x03001000u);
            }
            save_vu_matrix_and_load_optional(0);
            position = actor + (*(u32 *)(slots + 0x14) * 16u) + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddaz.xyzw acc, vf30, vf1z
                vmaddw.xyzw vf31, vf31, vf0w
            }
            dispatch_descriptor_record_phase_callbacks(*(void **)(slots + 0x1c));
            /* VU0 macro code */
            asm volatile {
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
            if (*(s32 *)(*(u8 **)(slots + 0x1c) + 0x38) < 0)
                *(void **)(slots + 0x1c) = 0;
        }
        func_0020C300();
    }
    if (*(s32 *)(D_004279D0 + 0x8c))
        func_002178D0(0x10);
}
