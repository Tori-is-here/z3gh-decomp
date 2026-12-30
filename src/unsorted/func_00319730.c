#include "m2c_prelude.h"
typedef struct { f32 x, y, z, w; } Vec4;

void set_resource_translation_context(void *, s32);
void func_00137930(s32, void *, s32, s32, s32);
void append_vu_render_record(void *, void *);
void flush_render_packet_batch(void);
extern Vec4 D_00412350;
extern Vec4 D_00412360;
extern Vec4 D_00412370;
extern Vec4 D_00412380;

void func_00319730(u8 *arg0)
{
    Vec4 pos0 = D_00412350;
    Vec4 pos1 = D_00412360;
    Vec4 uv0 = D_00412370;
    Vec4 uv1 = D_00412380;
    s32 index;
    u8 *base;
    u8 *resource;
    set_resource_translation_context(*(u8 **)(arg0 + 4), 0x3000);
    index = *(s16 *)(arg0 + 0xA) + *(s16 *)(arg0 + 0xC);
    base = *(u8 **)(arg0 + 4);
    resource = base + ((s32 *)(*(u8 **)(base + 0x14) + (s32)base))[index - *(s32 *)(base + 0x18)];
    pos0.x = *(f32 *)(arg0 + 0x18) - (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos1.x = *(f32 *)(arg0 + 0x18) + (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos0.y = *(f32 *)(arg0 + 0x1C) - (f32)*(s16 *)(resource + 0x12) / 2.0f;
    pos1.y = *(f32 *)(arg0 + 0x1C) + (f32)*(s16 *)(resource + 0x12) / 2.0f;
    uv1.x = (f32)*(s16 *)(resource + 0x10) - 0.5f;
    uv1.y = (f32)*(s16 *)(resource + 0x12) - 0.5f;
    func_00137930(0x40000C20, 0, index, 0x44, 5);
    append_vu_render_record(&pos0, &uv0);
    append_vu_render_record(&pos1, &uv1);
    flush_render_packet_batch();
}
