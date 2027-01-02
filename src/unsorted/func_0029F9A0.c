#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x10];
    f32 frame;
    u8 unknown_14[0x1C];
    f32 *angle;
} Node;

typedef struct Resources {
    u8 unknown_00[0x60];
    u8 *ground;
    u8 *icons;
    u8 unknown_68[0x24];
    Node *radar;
    Node *player;
    u8 unknown_94[8];
    Node *markers[64];
    u8 unknown_19C[3];
    s8 is_sounding[1];
} Resources;

typedef struct World {
    u8 unknown_0000[0x1AE0];
    s8 size;
} World;

typedef struct Marker {
    s32 id;
    s32 flags;
    u8 unknown_08[8];
    f32 position[4];
    u8 unknown_20[0x20];
} Marker;

typedef struct Map {
    u8 unknown_0000[0x80];
    Marker markers[64];
    u8 unknown_1080[0x140];
    f32 position[4];
    s16 angle;
} Map;

extern World *g_mode_reset_word_00428454;
extern Resources *g_mode_reset_word_00428464;
extern Map *D_0055ECC4 __attribute__((section(".data")));
extern f32 D_004960D0[];
extern f32 D_00427C80, D_00427C84, D_0042803C;
extern s32 D_00427C88;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void advance_render_animation_node(Node *, f32);
extern void append_vu_render_record(f32 *, f32 *);
extern void apply_render_position_vector(f32 *);
extern void collect_and_render_records_for_node(Node *);
extern s32 evaluate_hyper_control_condition_record(Marker *);
extern void flush_render_packet_batch(void);
extern void func_00137320(s32, s32, f32 *, s32, s32, s32);
extern void func_00137930(s32, f32 *, s32, s32, s32);
extern void func_00138610(f32 *);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void queue_zbuf_register_update(u32, u32);
extern void set_render_dispatch_mode(s32);
extern void set_resource_translation_context(u8 *, s32);
extern s32 update_render_state_token_pair(s32, u32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 sound)
{
    func_00145200(1, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(1, 0, sound, 0);
}

/* Draws the round radar: its rim, the ground below, the player and every visible marker in range. */
void func_0029F9A0(void)
{
    static f32 sound_time;
    f32 sine;
    f32 cosine;
    f32 color[4] = {0};
    f32 position[4];
    f32 coordinate[4];
    s32 saved;
    s32 i;
    f32 low;
    f32 high;
    f32 range;
    f32 scale;
    Marker *marker;
    Node *node;

    saved = update_render_state_token_pair(2, 0x30402);
    queue_zbuf_register_update(2, 1);
    set_render_dispatch_mode(1);
    color[3] = 0.2f;
    func_00137930(0x900, color, -1, 0x48, 0);
    position[0] = 384.0f;
    position[1] = 234.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    func_00138610(position);
    position[0] = 584.0f;
    position[1] = 434.0f;
    func_00138610(position);
    flush_render_packet_batch();
    color[3] = 1.0f;
    func_00137320(2, 0x900, color, -1, 0x48, 0);
    position[0] = 484.0f;
    position[1] = 334.0f;
    position[2] = 0.0f;
    func_00138610(position);
    for (i = 0; i <= D_00427C88; i++) {
        lookup_phase_sine_cosine((i << 16) / D_00427C88 & 0xFFFF, &sine, &cosine);
        position[0] = 484.0f + sine * D_00427C80;
        position[1] = 334.0f + cosine * D_00427C80;
        func_00138610(position);
    }
    flush_render_packet_batch();
    update_render_state_token_pair(2, 0x3C402);
    range = 4000.0f * g_mode_reset_word_00428454->size;
    scale = 256.0f / range;
    set_resource_translation_context(g_mode_reset_word_00428464->ground, 0x500000);
    color[0] = 0.0f;
    color[1] = 200.0f / 255.0f;
    color[2] = 25.0f / 255.0f;
    color[3] = 1.0f;
    func_00137930(0x40000924, color, 0, 0x44, 5);
    position[0] = 384.0f;
    position[1] = 234.0f;
    position[2] = 10.0f;
    coordinate[0] = 192.0f + D_0055ECC4->position[0] * scale - 32.0f;
    coordinate[1] = 192.0f + D_0055ECC4->position[2] * scale - 32.0f;
    coordinate[2] = 1.0f;
    coordinate[3] = 1.0f;
    append_vu_render_record(position, coordinate);
    position[0] += 200.0f;
    position[1] += 200.0f;
    coordinate[0] += 64.0f;
    coordinate[1] += 64.0f;
    append_vu_render_record(position, coordinate);
    flush_render_packet_batch();
    update_render_state_token_pair(2, 0x30402);
    node = g_mode_reset_word_00428464->player;
    use_textures(g_mode_reset_word_00428464->icons, 0x510000);
    position[0] = 484.0f;
    position[1] = 334.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    push_render_state_record(0);
    apply_render_position_vector(position);
    advance_render_animation_node(node, 1.0f);
    *node->angle = -(180.0f * D_0055ECC4->angle / 32768.0f);
    collect_and_render_records_for_node(node);
    pop_render_state_record();
    scale = 800.0f / range;
    marker = D_0055ECC4->markers;
    low = 0.5f * -range;
    high = 0.5f * range;
    for (i = 0; i < 64; i++, marker++) {
        if (marker->id != -1 && !(marker->flags & 0x40) && (marker->flags & 0x10) &&
            evaluate_hyper_control_condition_record(marker)) {
            position[0] = marker->position[0] - D_0055ECC4->position[0];
            position[1] = marker->position[2] - D_0055ECC4->position[2];
            if (position[0] <= low)
                position[0] += range;
            else if (position[0] >= high)
                position[0] -= range;
            if (position[1] <= low)
                position[1] += range;
            else if (position[1] >= high)
                position[1] -= range;
            position[0] *= scale;
            position[1] *= scale;
            if (position[0] * position[0] + position[1] * position[1] <= D_00427C84) {
                node = g_mode_reset_word_00428464->markers[i];
                position[0] += 484.0f;
                position[1] += 334.0f;
                push_render_state_record(0);
                apply_render_position_vector(position);
                advance_render_animation_node(node, 1.0f);
                collect_and_render_records_for_node(node);
                pop_render_state_record();
            }
        }
    }
    node = g_mode_reset_word_00428464->radar;
    use_textures(g_mode_reset_word_00428464->icons, 0x510000);
    if (node->frame == 0.0f)
        sound_time = 0.0f;
    if (sound_time <= 0.0f) {
        sound_time = 150.0f;
        if (g_mode_reset_word_00428464->is_sounding[0])
            play_sound(10);
    }
    sound_time -= D_0042803C;
    advance_render_animation_node(node, 1.0f);
    collect_and_render_records_for_node(node);
    set_render_dispatch_mode(0);
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(2, saved);
}
