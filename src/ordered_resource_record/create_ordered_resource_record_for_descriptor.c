#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vu_inline.h"
typedef union { u128 alignment; f32 lane[4]; } Vector;
typedef struct { Vector origin; OrderedResourceRegistrationContext context; } Frame;
extern s32 D_00428240;
extern OrderedResourceRecord *D_004D5500[128];
extern OrderedResourceRecord D_0051DF00,D_0051DF40;
extern void *memset_00125858(void *,s32,u32);
OrderedResourceRecord *create_ordered_resource_record_for_descriptor(OrderedResourceDescriptor *descriptor,
                                                                     u32 flags, s32 sort_key)
{
    OrderedResourceRecord *record;
    OrderedResourceRecord *cursor;
    DescriptorProcessingRecord *registered;
    OrderedResourceRegistrationContext context;
    Vector origin;
    u32 kind;
    record = D_004D5500[D_00428240++];
    if (D_00428240 >= 0x80)
        D_00428240 = 0;
    memset_00125858(record, 0, sizeof(*record));
    record->flags_08 = flags;
    record->sort_key_0c = sort_key;
    {
        u8 *dst = record->opaque_10_2f;
        vu_clear(dst);
    }
    {
        u8 *dst = record->opaque_10_2f + 0x10;
        vu_clear(dst);
    }
    cursor = D_0051DF00.next_00;
    while (cursor != &D_0051DF40 && !(cursor->sort_key_0c > sort_key))
        cursor = cursor->next_00;

    cursor->previous_04->next_00 = record;
    record->previous_04 = cursor->previous_04;
    cursor->previous_04 = record;
    record->next_00 = cursor;
    {
        f32 *dst = origin.lane;
        vu_clear(dst);
    }
    context.resource_parent = record;
    context.descriptor = descriptor;
    context.input_vector_10 = origin.lane;
    context.input_vector_14 = origin.lane;
    context.input_vector_18 = origin.lane;
    context.input_vector_1c = origin.lane;
    kind = descriptor->kind_flags_04 & 0xFFFF0000u;
    switch (kind) {
    case 0x10000u:
        registered = process_ordered_resource_descriptor_kind_0x10000(&context);
        registered->flags_08 |= 0x2000u;
        break;

    case 0x20000u:
        registered = process_ordered_resource_descriptor_kind_0x20000(&context);
        registered->flags_08 |= 0x2000u;
        break;
    }

    return record;
}
