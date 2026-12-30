#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4;

void func_0020C220(s32, Vec4 *, s32);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
s32 get_resource_header_entry(s32, s32);
void memset_00125858(void *, s32, s32);
f32 query_collision_height(s32, f32, f32);
u8 *register_priority_ordered_record(s32, void *, s32, void *, void *);
extern s32 D_00420DF8[];
extern s32 D_004D27CC[];
extern s32 D_004D27E0[];
extern void func_001F4F40();
extern void func_001F5080();

void func_001F7560(s32 arg0, Vec4 *pos, s32 arg2, s32 flags)
{
    s32 res = *D_004D27CC;
    s32 id;
    s32 e;
    s32 rec;
    Vec4 v;
    u8 *o;
    id = 0x9;
    if (flags & 4)
        id += 0x100;
    rec = 0;
    id += *D_004D27E0 << 7;
    e = get_resource_header_entry(res, id);
    if (e != 0)
        rec = create_ordered_resource_record_with_children(e, 0x02000001, 0);
    if (rec != 0) {
        vu_copy(&v, pos);
        v.y = query_collision_height(0, v.x, v.z);
        func_0020C220(rec, &v, 0);
        o = register_priority_ordered_record(0x85000000, D_00420DF8, 0, func_001F4F40, func_001F5080);
        *((s32 *)(o + 0x20)) &= ~0x800;
        *((s32 *)(o + 0x20)) |= 0x800;
        memset_00125858(o + 0x30, 0, 0x80);
        *((s32 *)(o + 0x38)) = rec;
        {
            s32 *p = (s32 *)(o + 0x30);
            p[1] = get_resource_header_entry(res, 0x280);
            p[0] = flags & 2;
        }
    }
}
