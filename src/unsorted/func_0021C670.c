#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vu_inline.h"
typedef struct {
    const void *position;
    u8 pad04[4];
    u8 *actor;
    u8 pad0C[8];
    s16 translation, resource;
} Request;
typedef struct {
    u8 pad00[8];
    void (*render)(u8 *);
    void (*retire)(void *);
    OrderedResourceRecord *record;
    u8 pad14[12];
    union { u128 align; f32 lane[4]; } position;
    u8 pad30[16];
    OrderedResourceDescriptorRoot *resource;
    u32 pad44;
    u32 bank;
    u8 pad4C[36];
} Effect;
typedef struct {
    u8 pad00[8];
    s32 base_index;
    u8 pad0C[8];
    
} ResourceTable;
M2C_UNK *func_00217720(s32,s64);
s32 func_00248190(s32);
void *memset_00125858(void *, int, unsigned);
void func_00214940(u8 *);
void func_00214B00(void *);
void func_0021C670(Request *arg)
{
    Effect *node = (Effect *)func_00217720(-1, 0x10);
    u8 *actor = arg->actor;
    if (node != 0) {
        u8 *payload;
        ResourceTable *table;
        s32 index;
        node->render = func_00214940;
        node->retire = func_00214B00;
        payload = (u8 *)(&node->position);
        memset_00125858(payload, 0, 0x50);
        index = arg->resource;
        table = (ResourceTable *)func_00248190(*((s32 *)(actor + 0x1350)));
        node->record = create_ordered_resource_record_with_children(
            ((OrderedResourceDescriptorRoot **)(((u8 *)table) + 0x14))[table->base_index + index],
            0x04000002u, 0);
        if (node->record) {
            s32 translation;
            vu_copy(payload, (void *)arg->position);
            translation = arg->translation;
            table = (ResourceTable *)func_00248190(*((s32 *)(actor + 0x1350)));
            *((OrderedResourceDescriptorRoot **)(payload + 0x20)) =
                ((OrderedResourceDescriptorRoot **)(((u8 *)table) + 0x14))[table->base_index + translation];
            *((u32 *)(payload + 0x28)) =
                *((s32 *)(actor + 0x1350)) * 0x600u + 0x03004000u + arg->translation * 0x30u;
        }
    }
}
