#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Picture {
    u8 unknown_00[0x10];
    s16 width, height;
} Picture;

typedef struct Pictures {
    u8 unknown_00[0x14];
    u32 table;
} Pictures;

extern f32 D_004280AC, D_004280B0;
extern Pictures *D_004283E8;
extern s32 D_004283EC;
extern s32 D_00427C58;
extern s32 D_00428438;
extern void emit_transformed_render_vertex(Vector4 *, Vector4 *, Vector4 *);
extern void flush_render_packet_batch(void);
extern void func_0028DBD0(void);
extern void func_00137930(u32, Vector4 *, s32, s32, u64);
extern void set_resource_translation_context(void *, u32);
extern u32 update_gs_display_mode(u32);

void func_00293C00(void)
{
    Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
    Vector4 upper;
    Vector4 lower;
    Vector4 upper_uv;
    Vector4 lower_uv;
    Pictures *pictures;
    s32 number;
    Picture *picture;
    s32 *table;
    u32 display;
    f32 offset;

    func_0028DBD0();
    display = update_gs_display_mode(0);
    pictures = D_004283E8;
    table = (s32 *)((u8 *)pictures + pictures->table);
    if (D_00428438 > 3 && D_00428438 <= 32 && D_00427C58 <= 10) {
        number = D_004283EC + 34;
        if (D_00427C58 >= 8 && (D_00428438 == 26 || D_00428438 == 32))
            number = 36;
        picture = (Picture *)((u8 *)pictures + table[number]);
        upper.v[0] = D_004280AC / 2.0f - 0.5f * picture->width - 0.5f;
        upper.v[1] = D_004280B0 / 2.0f - 30.0f - 79.0f + 0.5f * picture->height - 0.5f;
        upper.v[2] = 100.0f;
        upper_uv.v[0] = 0.0f;
        upper_uv.v[1] = 0.0f;
        upper_uv.v[2] = 1.0f;
        lower.v[0] = 0.5f + (upper.v[0] + picture->width);
        lower.v[1] = 0.5f + (upper.v[1] + picture->height);
        lower.v[2] = 100.0f;
        lower_uv.v[0] = picture->width;
        lower_uv.v[1] = picture->height;
        lower_uv.v[2] = 1.0f;
        set_resource_translation_context(D_004283E8, 0x43322110);
        func_00137930(0x40000C26, NULL, number, 0x44,
                      ((s64)(picture->width - 1)) << 14 | 0xAu | ((s64)(picture->height - 1)) << 34);
        emit_transformed_render_vertex(&upper, &color, &upper_uv);
        emit_transformed_render_vertex(&lower, &color, &lower_uv);
        upper.v[1] -= 1.0f;
        lower.v[1] -= 1.0f;
        lower.v[2] -= 1.0f;
        color.v[3] = 0.25f;
        emit_transformed_render_vertex(&upper, &color, &upper_uv);
        emit_transformed_render_vertex(&lower, &color, &lower_uv);
        upper.v[1] += 2.0f;
        lower.v[1] += 2.0f;
        lower.v[2] -= 1.0f;
        emit_transformed_render_vertex(&upper, &color, &upper_uv);
        emit_transformed_render_vertex(&lower, &color, &lower_uv);
        flush_render_packet_batch();
        offset = 0.5f * picture->height;
    } else {
        offset = 0.0f;
    }
    number = D_00428438;
    picture = (Picture *)((u8 *)D_004283E8 + table[number]);
    color.v[3] = 1.0f;
    upper.v[0] = D_004280AC / 2.0f - 0.5f * picture->width - 0.5f;
    upper.v[1] = D_004280B0 / 2.0f - 30.0f + offset - 0.5f * picture->height - 0.5f;
    upper.v[2] = 100.0f;
    upper.v[3] = 1.0f;
    upper_uv.v[0] = 0.0f;
    upper_uv.v[1] = 0.0f;
    upper_uv.v[2] = 1.0f;
    lower.v[0] = 0.5f + (upper.v[0] + picture->width);
    lower.v[1] = 0.5f + (upper.v[1] + picture->height);
    lower.v[2] = 100.0f;
    lower.v[3] = 1.0f;
    lower_uv.v[0] = picture->width;
    lower_uv.v[1] = picture->height;
    lower_uv.v[2] = 1.0f;
    set_resource_translation_context(D_004283E8, 0x43322110);
    func_00137930(0x40000C26, NULL, number, 0x44,
                  ((s64)(picture->width - 1)) << 14 | 0xAu | ((s64)(picture->height - 1)) << 34);
    emit_transformed_render_vertex(&upper, &color, &upper_uv);
    emit_transformed_render_vertex(&lower, &color, &lower_uv);
    upper.v[1] -= 1.0f;
    lower.v[1] -= 1.0f;
    lower.v[2] -= 1.0f;
    color.v[3] = 0.25f;
    emit_transformed_render_vertex(&upper, &color, &upper_uv);
    emit_transformed_render_vertex(&lower, &color, &lower_uv);
    upper.v[1] += 2.0f;
    lower.v[1] += 2.0f;
    lower.v[2] -= 1.0f;
    emit_transformed_render_vertex(&upper, &color, &upper_uv);
    emit_transformed_render_vertex(&lower, &color, &lower_uv);
    flush_render_packet_batch();
    update_gs_display_mode(display);
}
