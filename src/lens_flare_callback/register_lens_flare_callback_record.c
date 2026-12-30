#include "m2c_prelude.h"
#include "vu_inline.h"

s32 get_resource_header_entry(u8 *, s32);
void *memset_00125858(void *, s32, u32);
typedef struct Record Record;
Record *register_priority_ordered_record(u32, const char *, s32, void (*)(u8 *), void (*)(u8 *));
extern u8 D_004036D0[];
extern u8 D_00403CA0[];
extern u8 D_00420EC8[];
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27CC[];
extern s32 D_004D27E0[];
extern void func_001F3850(u8 *);
extern void func_001F3C90(u8 *);

typedef struct {
  u8 pad0[0x10];
  f32 v[4];
  u8 *p20;
  u8 pad2[4];
  s32 i28;
  u8 payload_tail[0x54];
} Rec;

void register_lens_flare_callback_record(void)
{
    Rec *rec;
    u8 *p;
    u8 *q;
    u8 *outer;
    s32 flags;
    q = D_00403CA0 + *g_scene_resource_context_clear_target * 0x5C;
    p = q + (*D_004D27E0 << 5) + 0x1C;
    if (*((s32 *)(p + 8)) < 0) {
        return;
    }
    outer = (u8 *)register_priority_ordered_record(0x86000000u, (const char *)D_00420EC8, 0, func_001F3850,
                                                   func_001F3C90);
    flags = 0x2800;
    rec = (Rec *)(outer + 0x30);
    *((s32 *)(outer + 0x20)) = 0x2800;
    memset_00125858(rec, 0, 0x80);
    rec->i28 = get_resource_header_entry((u8 *)(*D_004D27CC), 0x280);
    rec->p20 = D_004036D0 + *((s32 *)(p + 8)) * 0x10;
    vu_clear(rec->v);
    rec->v[2] = -1.0f;
}
