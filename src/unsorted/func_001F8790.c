#include "m2c_prelude.h"

extern s32 D_004D27CC[];
extern s32 D_004D27E0[];
extern u8 D_00420E98[];
extern void func_001F4F40(void);
extern void func_001F5080(void);
extern s32 get_resource_header_entry(s32, s32);
extern s32 create_ordered_resource_record_with_children(s32, s32, s32);
extern void func_0020C220(s32, s32, s32);
extern u8 *register_priority_ordered_record(u32, void *, s32, void (*)(void), void (*)(void));
extern void memset_00125858(void *, s32, s32);

void func_001F8790(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 resource;
    s32 header;
    s32 record;
    s32 offset;
    u8 *node;
    u8 *data;
    resource = *D_004D27CC;
    offset = 0;
    if (arg3 & 4) {
        offset += 0x100;
    }
    record = 0;
    header = get_resource_header_entry(resource, offset + (*D_004D27E0 << 7));
    if (((void *)header) != 0) {
        record = create_ordered_resource_record_with_children(header, 0x02000001, 0);
    }
    if (((void *)record) != 0) {
        func_0020C220(record, arg1, 0);
        node = register_priority_ordered_record(0x85000000, D_00420E98, 0, func_001F4F40, func_001F5080);
        *((u32 *)(node + 0x20)) &= ~0x800;
        *((u32 *)(node + 0x20)) |= 0x800;
        memset_00125858(node + 0x30, 0, 0x80);
        *((s32 *)(node + 0x38)) = record;
        data = node + 0x30;
        *((s32 *)(data + 4)) = get_resource_header_entry(resource, 0x280);
        *((s32 *)data) = arg3 & 2;
    }
}
