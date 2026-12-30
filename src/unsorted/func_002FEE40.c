#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { u8 gap[0x14]; u8 *header; } DrawAssets;
typedef struct DrawState DrawState;
extern DrawAssets *D_0042854C;
extern Vec4 D_004112C0, D_004112D0, D_004112E0, D_004112F0;
extern void set_resource_translation_context(u8 *, s32);
extern s32 update_gs_display_mode(s32);
extern void func_00137930(u32, Vec4 *, s32, s64, u64);
extern void append_vu_render_record(Vec4 *, Vec4 *);
extern void flush_render_packet_batch(void);

void func_002FEE40(DrawState *draw, s32 style)
{
    Vec4 pos0 = D_004112C0;
    Vec4 pos1 = D_004112D0;
    Vec4 uv0 = D_004112E0;
    Vec4 uv1 = D_004112F0;
    Vec4 color;
    s32 mode;
    s32 index = (s16)style;
    u8 *base = D_0042854C->header;
    s32 slot = index - *((s32 *)(base + 0x18));
    s32 *table = (s32 *)(*((u32 *)(base + 0x14)) + ((u32)base));
    u8 *resource = base + table[slot];
    pos0.x = 300.0f - *((s16 *)(resource + 0x10)) / 2.0f;
    pos1.x = 300.0f + *((s16 *)(resource + 0x10)) / 2.0f;
    pos0.y = 180.0f - *((s16 *)(resource + 0x12)) / 2.0f;
    pos1.y = 180.0f + *((s16 *)(resource + 0x12)) / 2.0f;
    pos1.z = 100.0f;
    pos0.z = 100.0f;
    uv1.x = *((s16 *)(resource + 0x10)) - 1.0f;
    uv1.y = *((s16 *)(resource + 0x12)) - 1.0f;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f;
    set_resource_translation_context(D_0042854C->header, 0x5800);
    mode = update_gs_display_mode(0);
    func_00137930(0x40000924U, &color, (s16)style, 0x44, 5);
    append_vu_render_record(&pos0, &uv0);
    append_vu_render_record(&pos1, &uv1);
    flush_render_packet_batch();
    update_gs_display_mode(mode);
}
