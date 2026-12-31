#include "m2c_prelude.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width;
    s16 height;
} Texture;
typedef struct Pack {
    u8 unknown_00[0x14];
    s32 offsets;
    s32 first;
} Pack;
typedef struct Mode {
    u8 unknown_00[0x18];
    Pack *pack;
    s32 unknown_1C;
    u64 lines;
} Mode;
typedef struct Scroll {
    f32 position;
    f32 maximum;
} Scroll;
extern Mode *g_mode_reset_word_004284D4;
extern s16 D_00426290[];
extern void queue_gs_scissor_rect(const void *, s32);
extern void set_resource_translation_context(void *, s32);
extern void func_00137930(s32, s32, s32, s32, s32);
extern void append_vu_render_record(void *, void *);
extern void flush_render_packet_batch(void);
static inline Texture *get_texture(Pack *pack, s32 number)
{
    s32 *offsets = (s32 *)(pack->offsets + (s32)pack);

    return (Texture *)((u8 *)pack + offsets[number - pack->first]);
}
void func_002BCD40(Scroll *scroll)
{
    f32 y = 0.0f;
    Mode *mode = g_mode_reset_word_004284D4;
    Vector area = {80.0f, 48.0f, 520.0f, 355.0f};
    s32 i;
    queue_gs_scissor_rect(&area, 0);
    {
        Vector start = {80.0f, 0.0f, 0.9f, 1.0f};
        Vector end = {520.0f, 0.0f, 0.9f, 1.0f};
        Vector start_uv = {0.0f, 0.0f, 1.0f, 0.0f};
        Vector end_uv = {0.0f, 0.0f, 1.0f, 0.0f};
        set_resource_translation_context(mode->pack, 0xFF00);
        for (i = 0; i < 60; i++) {
            f32 height;
            Texture *texture;
            s32 number;
            if (mode->lines & (((u64)1) << i)) {
                number = D_00426290[i];
                texture = get_texture(mode->pack, number);
                height = texture->height;
                start.y = (y + 58.0f) - scroll->position;
                y += height + 5.0f;
                end.y = start.y + height;
                if (start.y < (48.0f - height))
                    continue;
                if (start.y > 355.0f)
                    continue;
                end.x = start.x + texture->width;
                end_uv.x = texture->width;
                end_uv.y = texture->height;
                func_00137930(0x40001E24, 0, number, 0x44, 5);
                append_vu_render_record(&start, &start_uv);
                append_vu_render_record(&end, &end_uv);
                flush_render_packet_batch();
            }
        }
    }
    queue_gs_scissor_rect(0, 0);
    {
        f32 total = y;

        total += 5.0f;
        scroll->maximum = !(total < 307.0f) ? total - 307.0f : 0.0f;
    }
}
