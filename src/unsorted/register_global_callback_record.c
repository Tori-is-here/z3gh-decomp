#include "m2c_prelude.h"
typedef struct Input Input;

typedef struct Entry {
    s32 id;
    s32 unknown_04[3];
} Entry;

typedef struct Data {
    Entry *entry;
    u8 unknown_04[0xC];
    u8 unknown_10[0x10];
    u8 unknown_20[0x10];
    u8 unknown_30[0x50];
} Data;

typedef struct Record {
    u8 unknown_00[0x10];
    Input *input;
    u8 unknown_14[0xC];
    s32 flags;
    struct Record *next;
    u8 unknown_28[8];
    Data data;
} Record;

typedef struct Part {
    s8 kind;
    u8 unknown_01[0x1F];
} Part;

typedef struct Header {
    u8 unknown_00[0x10];
    s32 count;
    u8 unknown_14[8];
    Part *parts;
} Header;

typedef struct Model {
    u8 unknown_00[0x1C];
    Header **header;
} Model;

struct Input {
    u8 unknown_00[4];
    Model **model;
    u8 unknown_08[0x18];
};

typedef struct Region {
    struct {
        Entry *entries;
        u8 unknown_04[0x1C];
    } slots[2];

    u8 unknown_40[0x1C];
} Region;

extern Region D_00403CD0[];
extern const char D_00420EE0[];
extern Record D_004D2630[], D_004D26E0[];
extern s32 g_scene_resource_context_clear_target[], D_004D27E0[];
extern Input *D_004D27DC[];
extern void *memset(void *, s32, u32);
extern Record *register_priority_ordered_record(u32, const char *, Input *, void *, void *);
extern void func_001F5350(), func_001F5520();

void register_global_callback_record(Input *argument)
{
    s32 index;
    Record *record;
    Entry *list;
    Entry *entries;
    s32 group;
    s32 slot;
    Input *input;
    Entry *entry;
    s32 region;
    Record *cursor;
    s32 count;
    s32 i;
    Data *data;
    Header *header;
    s32 flags;
    Part *part;
    Record *created;

    input = argument;
    region = g_scene_resource_context_clear_target[0];
    slot = D_004D27E0[0];
    for (cursor = D_004D2630; cursor != D_004D26E0; cursor = cursor->next) {
        if (cursor->input == input)
            return;
    }
    created = register_priority_ordered_record(0x84000000, D_00420EE0, input, func_001F5350, func_001F5520);
    record = created;
    record->flags &= ~0x100;
    record->flags |= 0x100;
    header = *(*input->model)->header;
    flags = 0;
    if (header != 0) {
        i = 0;
        if (0 < (count = header->count)) {
            part = header->parts;
            do {
                if (part->kind == 0x58)
                    flags |= 0x200;
                i++;
                part++;
            } while (i < count);
        }
    }
    record->flags &= ~flags;
    record->flags |= flags;
    memset(&record->data, 0, sizeof(Data));
    entries = D_00403CD0[region].slots[slot].entries;
    list = entries;
    if (list != 0) {
        for (index = 0; list[index].id >= 0;) {
            entry = &list[index];
            group = entry->id - 100;
            if (group >= 0) {
                if (&D_004D27DC[0][group] == input) {
                    data = &record->data;
                    memset(data, 0, sizeof(Data));
                    data->entry = entry;
                    memset(data->unknown_10, 0, 16);
                    memset(data->unknown_20, 0, 16);
                }
                for (; group == entry->id - 100; entry++)
                    index++;
            } else {
                index++;
            }
        }
    }
}
