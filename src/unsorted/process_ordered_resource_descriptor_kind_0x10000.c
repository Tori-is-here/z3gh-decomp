#include "m2c_prelude.h"
#include <stddef.h>

typedef struct Descriptor Descriptor;
typedef struct Record Record;
typedef struct Registration Registration;
typedef struct RecordLink RecordLink;

struct Descriptor {
    u8 pad00[4];
    union {
        u32 flags;
        u16 callback_index;
    } kind;
    u8 pad08[0x1C];
    Descriptor *children;
    Descriptor *next;
};

struct Registration {
    void *owner;
    Record *result;
    Descriptor *descriptor;
    void *runtime;
    const f32 *input_vector_10;
    const f32 *input_vector_14;
    const f32 *input_vector_18;
    const f32 *input_vector_1c;
};

struct RecordLink {
    RecordLink *next;
    RecordLink *prev;
};

struct Record {
    RecordLink siblings;
    u8 pad08[8];
    void *owner;
    Descriptor *descriptor;
    u8 pad18[8];
    void *volatile runtime;
    u8 pad24[4];
    RecordLink child_anchor;
    RecordLink *child_sentinel;
    RecordLink *volatile child_tail;
    u32 child_count;
    RecordLink link_anchor;
    RecordLink *link_sentinel;
    RecordLink *link_tail;
    u32 link_count;
};

typedef struct {
    void (*call)(Registration *);
    u8 pad04[12];
} CallbackRow;

typedef char RecordLayout[(sizeof(Record)==0x50 && offsetof(Record,child_tail)==0x34) ? 1 : -1];
typedef char DescriptorLayout[(offsetof(Descriptor,children)==0x24 && offsetof(Descriptor,next)==0x28 && sizeof(CallbackRow)==0x10 && sizeof(Registration)==0x20) ? 1 : -1];

extern s32 D_00428250, D_00428258;
extern Record *D_004DBB00[256];
extern void *D_004DBF00[2048];
/* Each 16-byte row supplies the original enter callback. Other phases use different fields. */
extern const CallbackRow D_00404640[];
extern void *memset_00125858(void *, s32, s32);
extern void append_descriptor_record_to_owner(void *, Record *);
extern Record *create_nested_resource_descriptor_record(void *, Descriptor *);

Record *process_ordered_resource_descriptor_kind_0x10000(Registration *context)
{
    Record *r;
    Descriptor *child;
    void *runtime;

    r = D_004DBB00[D_00428250];
    D_00428250++;
    if (D_00428250 >= 0x100)
        D_00428250 = 0;
    memset_00125858(r, 0, sizeof(*r));
    r->owner = context->owner;
    r->descriptor = context->descriptor;
    r->child_anchor.next = (RecordLink *)&r->child_sentinel;
    r->child_tail = &r->child_anchor;
    r->link_anchor.next = (RecordLink *)&r->link_sentinel;
    r->link_tail = &r->link_anchor;
    append_descriptor_record_to_owner(context->owner, r);
    runtime = D_004DBF00[D_00428258];
    D_00428258++;
    if (D_00428258 >= 0x800)
        D_00428258 = 0;
    r->runtime = runtime;
    context->runtime = r->runtime;
    D_00404640[context->descriptor->kind.callback_index].call(context);

    child = context->descriptor->children;
    if (child != 0) {
        do {
            if ((child->kind.flags & 0xffff0000u) != 0x30000u) {
                Record *nested = create_nested_resource_descriptor_record(context->owner, child);
                nested->siblings.prev = r->child_tail;
                nested->siblings.next = r->child_tail->next;
                r->child_tail->next = &nested->siblings;
                r->child_tail = &nested->siblings;
                r->child_count++;
            }
            child = child->next;
        } while (child != 0);
    }
    return r;
}
