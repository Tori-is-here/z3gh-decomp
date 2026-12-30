#include "m2c_prelude.h"
void *get_current_collision_scene_record_plus_10(void);
void *memset_00125858(void *, s32, u32);
typedef union { u128 aligned[3]; struct { s32 field; u8 padding[12]; u8 vector[16]; u8 tail[16]; } setup; } LightSetup;
extern void (*g_lighting_scene_setup_callbacks[])(s32, const void *);
void dispatch_character_light_scene_with_current_vector(u8 *option)
{
    LightSetup context;
    u8 *dst;
    u8 *src;
    u32 selector;
    if (0 != option) {
        selector = 0;
    } else {
        selector = -1;
    }
    memset_00125858(&context, 0, 0x30);
    context.setup.field = 0;
    src = get_current_collision_scene_record_plus_10();
    dst = context.setup.vector;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    g_lighting_scene_setup_callbacks[0](selector, &context);
}
