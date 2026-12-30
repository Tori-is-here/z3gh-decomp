#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vu_inline.h"

typedef union RegistrationVector {
    u128 alignment;
    float components[4];
} RegistrationVector;

typedef struct RegistrationFrame {
    RegistrationVector origin;
    OrderedResourceRegistrationContext context;
} RegistrationFrame;

extern s32 D_00428240;
extern OrderedResourceRecord *D_004D5500[128];
extern OrderedResourceRecord D_0051DF00;
extern OrderedResourceRecord D_0051DF40;
extern void *memset_00125858(void *, int, unsigned);

OrderedResourceRecord *
create_ordered_resource_record_with_children(OrderedResourceDescriptorRoot *descriptor_root,
                                             uint32_t record_flags, int32_t sort_key)
{
    OrderedResourceRecord *record;
    OrderedResourceRecord *cursor;
    OrderedResourceDescriptor *descriptor;
    OrderedResourceRegistrationContext context;
    RegistrationVector origin;
    record = D_004D5500[D_00428240++];
    if (D_00428240 >= 0x80)
        D_00428240 = 0;
    memset_00125858(record, 0, sizeof(*record));
    record->flags_08 = record_flags;
    record->sort_key_0c = sort_key;
    vu_clear(record->opaque_10_2f);
    vu_clear(record->opaque_10_2f + 0x10);
    cursor = D_0051DF00.next_00;
    while (cursor != &D_0051DF40 && !(cursor->sort_key_0c > sort_key))
        cursor = cursor->next_00;

    cursor->previous_04->next_00 = record;
    record->previous_04 = cursor->previous_04;
    cursor->previous_04 = record;
    record->next_00 = cursor;
    descriptor =
        (OrderedResourceDescriptor *)(((u8 *)descriptor_root) + descriptor_root->descriptor_chain_offset_0c);
    vu_clear(&origin);
    while (descriptor != 0) {
        {
            uint32_t kind;
            DescriptorProcessingRecord *registered;
            context.resource_parent = record;
            context.descriptor = descriptor;
            context.input_vector_10 = origin.components;
            context.input_vector_14 = origin.components;
            context.input_vector_18 = origin.components;
            context.input_vector_1c = origin.components;
            kind = descriptor->kind_flags_04 & 0xffff0000u;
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
        }
        descriptor = descriptor->next_28;
    }

    return record;
}
