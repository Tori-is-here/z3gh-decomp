#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vu_inline.h"
typedef struct SpawnRetireObject SpawnRetireObject;
extern s32 func_0020D360(s32, s32, s32);
extern u8 *func_0020D490(s32, s32, s32);
extern u8 *func_0020D630(s32, s32, s32);
extern void func_00211BC0(s32);
extern M2C_UNK *func_00217720(s32, s64);
extern OrderedResourceRecord *create_ordered_resource_record_with_children(OrderedResourceDescriptorRoot *,u32,s32);
extern void *memset_00125858(void *,s32,u32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void write_motion_matrix_from_quaternion(f32 *, const void *, const void *);
extern u8 *D_004279D0;
extern u8 D_0051E750[];
extern void func_002139F0(u8 *);
extern void func_00214050(u8 *);
extern void func_00214AB0(SpawnRetireObject *);

void func_00215540(u8 *arg0)
{
    s32 owner;
    u8 *record;
    u8 *body;
    u8 *table;
    unsigned long long kind;
    u8 *resource;
    s64 key;
    s32 flags;
    s32 count;
    f32 value;
    s16 mode;
    owner = *((s32 *)(*((u8 **)(arg0 + 0x6c)) + 0x1350));
    mode = *((s16 *)(arg0 + 0x54));
    if (((u32)(mode - 11)) < 2) {
        record = (u8 *)func_00217720((s16)owner, *((s16 *)(arg0 + 0x50)));
        if (!record) {
            return;
        }
        *((void (**)(u8 *))(record + 8)) = func_002139F0;
        *((s32 *)(record + 12)) = 0;
        value = *((f32 *)(arg0 + 0x84));
        if (value) {
            *((f32 *)(record + 0x18)) = value;
        } else {
            *((f32 *)(record + 0x18)) = 100.0f;
        }
        body = record + 0x20;
        memset_00125858(body, 0, 0x50);
        record = D_0051E750 + *((s16 *)(arg0 + 0x90)) * 0x2140;
        func_00211BC0(*((s16 *)(arg0 + 0x90)));
        vu_copy(record + 0x10, arg0);
        *((s32 *)(body + 0x3c)) = *((s32 *)(arg0 + 0x78));
        *((s16 *)(body + 0x46)) = *((s16 *)(arg0 + 0x90));
        *((s16 *)(body + 0x48)) = *((s16 *)(arg0 + 0x5a));
        *((s16 *)(body + 0x4a)) = *((s16 *)(arg0 + 0x5c));
        *((s32 *)(body + 0x2c)) = *((s32 *)(arg0 + 0x74));
    }
    record = (u8 *)func_00217720((s16)owner, *((s16 *)(arg0 + 0x50)));
    if (!record) {
        return;
    }
    *((void (**)(u8 *))(record + 8)) = func_00214050;
    *((void (**)(SpawnRetireObject *))(record + 12)) = func_00214AB0;
    body = record + 0x20;
    *((f32 *)(record + 0x18)) = *((f32 *)(arg0 + 0x84));
    memset_00125858(body, 0, 0x50);
    kind = *((s16 *)(arg0 + 0x50));
    owner = *((s32 *)(*((u8 **)(arg0 + 0x6c)) + 0x1350));
    resource = func_0020D630(owner, *((s16 *)(arg0 + 0x96)), *((s16 *)(arg0 + 0xa2)));
    if (resource) {
        key = ((s64)kind) << 48 >> 48;
        switch (key) {
        case 1:
            if (owner) {
                flags = 0x04000020;
            } else {
                flags = 0x04000010;
            }
            break;

        case 2:
            if (owner) {
                flags = 0x04000008;
            } else {
                flags = 0x04000004;
            }
            break;

        case 4:
            if (owner) {
                flags = 0x00400020;
            } else {
                flags = 0x00400010;
            }
            break;

        case 8:
            flags = 0x00400008;
            break;

        case 16:
            flags = 0x04000002;
            break;

        case 0x400:
            flags = 0x04000040;
            break;

        case 0x800:
            if (owner) {
                flags = 0x04000100;
            } else {
                flags = 0x04000080;
            }
            break;

        default:
            flags = 0;
            break;
        }

        *((OrderedResourceRecord **)(record + 0x10)) =
            create_ordered_resource_record_with_children((OrderedResourceDescriptorRoot *)resource, flags, 0);
    }
    owner = *((s32 *)(*((u8 **)(arg0 + 0x6c)) + 0x1350));
    *((u8 **)(body + 0x20)) = func_0020D630(owner, *((s16 *)(arg0 + 0x94)), *((s16 *)(arg0 + 0xa0)));
    *((s32 *)(body + 0x28)) = func_0020D360(owner, *((s16 *)(arg0 + 0x94)), *((s16 *)(arg0 + 0xa0)));
    count = *((s16 *)(arg0 + 0xa4));
    if (count > 0) {
        *((u8 **)(body + 0x24)) = func_0020D490(owner, *((s16 *)(arg0 + 0x98)), count);
    } else {
        *((u8 **)(body + 0x24)) = 0;
    }
    if (*((s32 *)(record + 0x10))) {
        table = D_0051E750 + *((s16 *)(arg0 + 0x90)) * 0x2140;
        func_00211BC0(*((s16 *)(arg0 + 0x90)));
        record = D_0051E750 + *((s16 *)(arg0 + 0x90)) * 0x2140 + 0x40;
        save_vu_matrix_and_load_optional(record);
        vu_load_position(arg0);
        vu_store_transform(record);
        vu_restore_transform();
        write_motion_matrix_from_quaternion((f32 *)(table + 0x40), arg0 + 0x40, arg0);
        *((s16 *)(body + 0x46)) = *((s16 *)(arg0 + 0x90));
        *((s16 *)(body + 0x48)) = *((s16 *)(arg0 + 0x5a));
        *((s16 *)(body + 0x4a)) = *((s16 *)(arg0 + 0x5c));
        *((s32 *)(body + 0x34)) = *((s32 *)(arg0 + 0x70));
        *((s16 *)(body + 0x44)) = *((s32 *)(arg0 + 0x68));
    }
}
