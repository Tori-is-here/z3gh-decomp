#include "m2c_prelude.h"

typedef union SceneQuadColor {
    u128 alignment;
    f32 rgba[4];
} SceneQuadColor;
typedef union SceneQuadPosition {
    u128 alignment;
    struct { f32 x, y, z, w; } xyzw;
} SceneQuadPosition;
typedef union SceneQuadTexcoord {
    u128 alignment;
    struct { f32 x, y, z; } xyz;
} SceneQuadTexcoord;
typedef struct SceneQuadEntry {
    u8 pad00[0x10];
    s16 width, height;
} SceneQuadEntry;
typedef struct SceneQuadResource {
    u8 pad00[0x14];
    u32 selection_table;
} SceneQuadResource;

extern f32 D_004280AC, D_004280B0;
extern u8 *D_004283E8;
extern u32 update_gs_display_mode(u32);
extern void set_resource_translation_context(const void *, u32);
extern void func_00137930(u32, const void *, s32, s32, u64);
extern void append_two_projected_render_records(const f32 *, const f32 *);
extern void emit_transformed_render_vertex(const void *, const f32 *, const void *);
extern void flush_render_packet_batch(void);

void func_0028D780(s32 row)
{
    SceneQuadColor color;
    SceneQuadPosition upper;
    SceneQuadPosition lower;
    f32 *upper_y;
    SceneQuadTexcoord upper_uv;
    SceneQuadTexcoord lower_uv;
    u32 display;
    const s32 *offsets;
    f32 *upper_z;
    f32 *alpha;
    f32 *lower_y;
    f32 *lower_z;
    const SceneQuadEntry *entry;
    display = update_gs_display_mode(0);
    color.rgba[0] = 0.0f;
    *(&color.rgba[1]) = 0.0f;
    color.rgba[2] = 1.0f;
    alpha = &color.rgba[3];
    *alpha = 1.0f;
    upper.xyzw.x = D_004280AC / 2.0f - 40.0f;
    upper_y = &upper.xyzw.y;
    *upper_y = 79.0f + D_004280B0 / 2.0f - 22.0f;
    upper_z = &upper.xyzw.z;
    *upper_z = 90.0f;
    upper.xyzw.w = 1.0f;
    lower.xyzw.x = 80.0f + upper.xyzw.x;
    lower_y = &lower.xyzw.y;
    *lower_y = 44.0f + *upper_y;
    lower_z = &lower.xyzw.z;
    *lower_z = *upper_z;
    lower.xyzw.w = 1.0f;
    func_00137930(0x100, color.rgba, -1, 0, 0);
    append_two_projected_render_records(&upper.xyzw.x, &lower.xyzw.x);
    flush_render_packet_batch();
    offsets = (const s32 *)(D_004283E8 + ((const SceneQuadResource *)D_004283E8)->selection_table);
    entry = (const SceneQuadEntry *)(D_004283E8 + offsets[33]);
    color.rgba[0] = 1.0f;
    *(&color.rgba[1]) = 1.0f;
    color.rgba[2] = 1.0f;
    *alpha = 1.0f;
    upper.xyzw.x = D_004280AC / 2.0f - 0.5f * entry->width - 0.5f;
    *upper_y = 79.0f + D_004280B0 / 2.0f - 0.5f * entry->height - 0.5f;
    *upper_z = 80.0f;
    upper_uv.xyz.x = 0.0f;
    upper_uv.xyz.y = 0.0f;
    upper_uv.xyz.z = 1.0f;
    lower.xyzw.x = 0.5f + (upper.xyzw.x + entry->width);
    *lower_y = 0.5f + (*upper_y + entry->height);
    *lower_z = 80.0f;
    lower_uv.xyz.x = entry->width;
    lower_uv.xyz.y = entry->height;
    lower_uv.xyz.z = 1.0f;
    set_resource_translation_context(D_004283E8, 0x43322110);
    func_00137930(0x40000C26, 0, 0x21, 0x44,
                 ((s64)(entry->width - 1)) << 14 | 0xAu | ((s64)(entry->height - 1)) << 34);
    emit_transformed_render_vertex(&upper, color.rgba, &upper_uv);
    emit_transformed_render_vertex(&lower, color.rgba, &lower_uv);
    *upper_y -= 1.0f;
    *lower_y -= 1.0f;
    *lower_z -= 1.0f;
    *alpha = 0.25f;
    emit_transformed_render_vertex(&upper, color.rgba, &upper_uv);
    emit_transformed_render_vertex(&lower, color.rgba, &lower_uv);
    *upper_y += 2.0f;
    *lower_y += 2.0f;
    *lower_z -= 1.0f;
    emit_transformed_render_vertex(&upper, color.rgba, &upper_uv);
    emit_transformed_render_vertex(&lower, color.rgba, &lower_uv);
    flush_render_packet_batch();
    color.rgba[0] = 0.0f;
    *(&color.rgba[1]) = 0.0f;
    color.rgba[2] = 0.0f;
    *alpha = 0.5f;
    upper.xyzw.x = D_004280AC / 2.0f - 40.0f;
    *upper_y = 79.0f + D_004280B0 / 2.0f - 22.0f * row;
    *upper_z = 70.0f;
    lower.xyzw.x = 80.0f + upper.xyzw.x;
    *lower_y = 22.0f + *upper_y;
    *lower_z = 70.0f;
    func_00137930(0x900, color.rgba, -1, 0x44, 0);
    append_two_projected_render_records(&upper.xyzw.x, &lower.xyzw.x);
    flush_render_packet_batch();
    update_gs_display_mode(display);
}
