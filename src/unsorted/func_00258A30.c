#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct { f32 left, top, right, bottom; } GlyphRect;
typedef struct {
    f32 timing;
    u32 flags;
    u8 pad08[8];
    u32 text_resource;
    u32 render_resource;
    s16 count;
    s16 mode;
    u8 pad1c[4];
    f32 origin[4];
    u8 pad30[0x10];
    GlyphRect inset;
    f32 direction[4];
} GlyphDraw;
typedef struct EntryBank EntryBank;
typedef struct {
    u8 *scene;
    s32 context;
    s16 index;
    s16 secondary;
} EntryResult;

extern s32 func_00258180(const EntryBank *, s32, EntryResult *);
extern void *memset_00125858(void *, int, u32);
extern f32 func_00257E40(u8 *, u8 *, f32, f32);

f32 func_00258A30(const EntryBank *ctx, u8 *record)
{
    s32 lookup_result;
    EntryResult entry;
    GlyphDraw packet;
    f32 width;
    f32 height;
    const u8 *scene;
    const s32 *offsets;
    const u8 *frame;
    long first;
    u32 index_or_flags;
    lookup_result = func_00258180(ctx, *((s16 *)(record + 0x34)), &entry);
    if (lookup_result == 0)
        return *((f32 *)record);
    index_or_flags = entry.index;
    scene = entry.scene;
    first = *((const s32 *)(scene + 0x18));
    offsets = (const s32 *)(*((const s32 *)(scene + 0x14)) + ((u32)scene));
    frame = scene + *((const s32 *)(((const u8 *)offsets) + (index_or_flags - ((s32)first)) * 4));
    width = *((const s16 *)(frame + 0x10));
    height = *((const s16 *)(frame + 0x12));
    memset_00125858(&packet, 0, sizeof(packet));
    {
        f32 *target = packet.origin;
        vu_copy(target, record);
    }
    packet.inset.top = 0.5f;
    packet.inset.right = width - 0.5f;
    packet.inset.bottom = height - 0.5f;
    {
        f32 *target = packet.direction;
        vu_copy(target, record + 0x10);
    }
    packet.timing = 0.0f;
    index_or_flags = *((u32 *)(record + 0x30));
    packet.flags = (index_or_flags & 0x30000) >> 15 | 1;
    packet.text_resource = (u32)entry.scene;
    packet.render_resource = entry.context;
    packet.count = entry.index;
    packet.mode = 0;
    return func_00257E40((u8 *)(&packet), record, width, height);
}
