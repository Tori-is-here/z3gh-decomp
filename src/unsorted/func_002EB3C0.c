#include "m2c_prelude.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Texture { u8 unknown_00[0x10]; s16 width, height; } Texture;
typedef struct Pack { u8 unknown_00[0x14]; s32 offsets; s32 first; } Pack;
typedef struct Subtitle { s32 unknown_00; s16 state; u8 unknown_06[0x4E]; Pack *pack; } Subtitle;
typedef struct Mode { u8 unknown_00[0xC]; s32 slot; s32 unknown_10; Subtitle *subtitle; } Mode;
typedef struct Movie { u8 unknown_000[8]; s32 width; s32 height; u8 unknown_010[8]; u64 texture; u8 unknown_020[0xF0]; } Movie;
extern Mode *g_mode_reset_word_00428518;
extern Movie D_004360C0[];
extern f32 D_004280AC, D_004280B0, D_00428090;
extern s16 D_00427DC8;
extern void *func_00143F40(s32);
extern void func_00137930(s32, s32, s32, s32, u64);
extern void append_vu_render_record(const void *, const void *);
extern void flush_render_packet_batch(void);
extern void prepare_dual_context_records(s32);
extern s32 func_00143EA0(s32, char *, s32, s32);
extern long func_00129D78(const char *, s32 *, s32);
extern void set_resource_translation_context(void *, s32);
static inline Texture *get_texture(Pack *pack, s32 number)
{
    return (Texture *)((u8 *)pack + ((s32 *)(pack->offsets + (s32)pack))[number - pack->first]);
}
static inline void update_subtitle(s32 slot)
{
    char text[128];
    s32 end;
    if (func_00143EA0(slot, text, 0x80, 0) == 0)
        return;
    end = 0;
    {
        s32 number;
        Pack *pack;
        Vector position;
        Vector uv;
        Texture *texture;
        f32 width;
        f32 height;
        number = func_00129D78(text, &end, 10);
        pack = g_mode_reset_word_00428518->subtitle->pack;
        set_resource_translation_context(pack, 0);
        texture = get_texture(pack, number);
        width = texture->width;
        height = texture->height;
        position.w = 1.0f;
        position.z = 0.0f;
        func_00137930(0x40000C24, 0, number, 0x44, 0xA | (u64)((s32)width - 1) << 14 | (u64)((s32)height - 1) << 34);
        position.x = D_004280AC / 2.0f - width / 2.0f;
        position.y = D_00428090 - height - 5.0f;
        uv.x = 0.5f;
        uv.y = 0.5f;
        append_vu_render_record(&position, &uv);
        position.x = D_004280AC / 2.0f + width / 2.0f;
        position.y = D_00428090 - 5.0f;
        uv.x = 0.5f + width;
        uv.y = 0.5f + height;
        append_vu_render_record(&position, &uv);
        flush_render_packet_batch();
    }
}
void func_002EB3C0(void)
{
    s32 slot = g_mode_reset_word_00428518->slot;
    void *frame = func_00143F40(slot);
    if (frame == 0)
        return;
    if (frame == (void *)-1)
        return;
    {
        Vector position;
        Vector uv;
        func_00137930(0x40000424, 0, -1, 0, D_004360C0[slot].texture);
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        position.w = 1.0f;
        uv.x = 0.0f;
        uv.y = 0.0f;
        uv.z = 1.0f;
        uv.w = 1.0f;
        append_vu_render_record(&position, &uv);
        position.x = D_004280AC;
        position.y = D_004280B0;
        uv.x = D_004360C0[slot].width;
        uv.y = D_004360C0[slot].height;
        append_vu_render_record(&position, &uv);
        flush_render_packet_batch();
    }
    prepare_dual_context_records(2);
    if (D_00427DC8 == 0)
        return;
    if (g_mode_reset_word_00428518->subtitle != 0 && g_mode_reset_word_00428518->subtitle->state != 3)
        return;
    update_subtitle(slot);
}
