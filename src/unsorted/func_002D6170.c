#include "m2c_prelude.h"

s32 create_ordered_resource_record_with_children(s32, s32, s32);
s32 get_resource_header_entry(s32, s32);
void memset_00125858(void *, s32, s32);
void *register_priority_ordered_record(s32, void *, s32, void *, void *);
extern s32 D_004269C0[];
extern s32 D_004D27CC[];
extern void func_002D6110();
extern void func_002D60B0();

typedef struct {
  u8 pad[0x20];
  s32 flags;
  u8 pad2[0xC];
  u8 buf[8];
  s32 rec;
} Obj;

typedef struct {
  s32 a;
  s32 b;
  s32 rec;
  s32 pad[29];
} Buf;

void func_002D6170(void)
{
    s32 id = D_004D27CC[0];
    s32 e;
    s32 rec = 0;
    Obj *o;
    e = get_resource_header_entry(id, 0x212);
    if (((void *)e) != 0) {
        rec = create_ordered_resource_record_with_children(e, 0x02000004, 0);
    }
    if (((void *)rec) != 0) {
        o = register_priority_ordered_record(0x85000000, D_004269C0, 0, func_002D6110, func_002D60B0);
        o->flags &= ~0x800;
        o->flags |= 0x800;
        memset_00125858(o->buf, 0, 0x80);
        o->rec = rec;
        o = (Obj *)o->buf;
        *((s32 *)(&o->pad[4])) = get_resource_header_entry((0, id), 0x280);
    }
}
