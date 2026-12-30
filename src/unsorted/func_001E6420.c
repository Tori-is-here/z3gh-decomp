#include "m2c_prelude.h"
extern u8 *g_render_data_base;
extern s32 select_character_animation_variant(u8 *, s32);
extern s32 refresh_character_animation_resource_binding(u8 *);
extern void *memset(void *, s32, u32);
extern void update_motion_track_sample_history(u8 *, s32, s32);
typedef struct Body {
    u8 buffers[8][0x30];
    u8 *tracks[8];
    s32 unknown_1A0;
    s32 owner;
    s8 unknown_1A8[9];
    u8 unknown_1B1[3];
    f32 unknown_1B4;
    s32 unknown_1B8;
    f32 unknown_1BC;
    s32 unknown_1C0;
    s16 unknown_1C4;
    u8 unknown_1C6[0x7E];
    s32 unknown_244;
    u8 unknown_248[8];
} Body;
static inline void initialize_body(Body *body, s32 owner)
{
    s32 i;
    memset(body, 0, sizeof(Body));
    body->unknown_1BC = -1.0f;
    body->unknown_1B4 = 1.0f;
    body->owner = owner;
    body->unknown_1C4 = 0;
    body->unknown_1B8 = 0;
    body->unknown_1A8[6] = 0;
    body->unknown_1A8[7] = 0;
    body->unknown_1A8[8] = 0;
    body->unknown_1A8[0] = 0;
    body->unknown_1A0 = 0;
    body->unknown_1A8[1] = 0;
    body->unknown_1A8[2] = 0;
    body->unknown_1A8[3] = 0;
    body->unknown_1A8[4] = 0;
    body->unknown_1A8[5] = 0;
    body->unknown_244 = 0;
    body->unknown_1C0 = 0;
    for (i = 0; i < 8; i++)
        body->tracks[i] = body->buffers[i];
}
void func_001E6420(u8 *character)
{
    *(s32 *)(character + 0x5F0) = 0x100;
    *(s32 *)(character + 0x600) = 0;
    *(u64 *)(character + 0x5F8) = 0x42;
    select_character_animation_variant(character, -1);
    refresh_character_animation_resource_binding(character);
    *(s8 *)(character + 0x66D) = 0;
    *(s8 *)(character + 0x66C) = 1;
    *(s8 *)(character + 0x66E) = 0;
    initialize_body((Body *)(character + 0x2D0), *(s32 *)(g_render_data_base + 0x824));
    update_motion_track_sample_history(*(u8 **)(character + 0x540), 0, 0);
    *(s32 *)(character + 0x640) = -1;
    *(s32 *)(character + 0x644) = 0;
    *(s32 *)(character + 0x648) = 0;
    *(f32 *)(character + 0x654) = 1.0f;
    *(f32 *)(character + 0x64C) = 1.0f;
    *(f32 *)(character + 0x658) = 0.0f;
    *(s32 *)(character + 0x5F0) = 0;
}
