#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct TransformLink TransformLink;
struct TransformLink {
    TransformLink *next;
    u32 reserved;
    u8 *record;
};

void func_0020C160(u8 *resource, void *offset)
{
    TransformLink *link;
    u8 *record;
    {
        u8 *position = resource + 0x10;
        vu_add(position, position, offset);
    }
    link = *((TransformLink **)(resource + 0x30));
    while (link != 0) {
        record = link->record;
        if ((*((u32 *)(record + 8)) & 0x2000) == 0)
            goto advance_link;
        if ((*((u32 *)(*((u8 **)(record + 0x14)) + 8)) & 0x04000000) != 0)
            goto advance_link;
        if (*((u8 **)(record + 0x20)) != 0) {
            u8 *position = *((u8 **)(record + 0x20)) + 0x10;
            vu_add(position, position, offset);
        }
        if (*((s32 *)(record + 0x4C)) != 0) {
            u8 *child = *((u8 **)(record + 0x3C));
            u8 *end = record + 0x44;
            while (child != end) {
                {
                    u8 *position = child + 0x10;
                    vu_add(position, position, offset);
                }
                child = *((u8 **)child);
            }
        }
    advance_link:
        link = link->next;
    }
}
