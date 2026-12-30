#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include <stddef.h>
#include "vu_inline.h"
typedef struct {
    const void *position;
    u8 reserve[0x1c];
    s16 index;
    s16 table_slot;
} SceneSpawnArg;
typedef struct {
    u8 reserve[8];
    void (*render)(u8 *);
    void (*retire)(void *);
    OrderedResourceRecord *record;
    u8 reserve14[0xc];
    union { u128 aligned; f32 f[4]; } positions;
    u8 reserve30[0x10];
    OrderedResourceDescriptorRoot *resource;
    s32 reserve44;
    u32 bank;
    u8 reserve4c[0x24];
} SceneSpawn;
typedef char SpawnLayout[(offsetof(SceneSpawn, positions) == 0x20 && offsetof(SceneSpawn, bank) == 0x48 && sizeof(SceneSpawn) == 0x70 && offsetof(SceneSpawnArg, table_slot) == 0x22) ? 1 : -1];
SceneSpawn *func_00217720(s32,s32);
void memset_00125858(void *,s32,s32);
extern OrderedResourceDescriptorRoot **D_004279D4;
void func_00214940(u8 *);
void func_00214B00(void *);

void func_00218B60(SceneSpawnArg *arg)
{
    SceneSpawn *node = func_00217720(-1, 0x10);
    s32 index = arg->index;
    if (node) {
        void *dest;
        OrderedResourceDescriptorRoot *resource;
        node->render = func_00214940;
        node->retire = func_00214B00;
        dest = &node->positions;
        memset_00125858(dest, 0, 0x50);
        resource = D_004279D4[index];
        if (resource)
            node->record = create_ordered_resource_record_with_children(resource, 0x04000002, 0);
        if (node->record) {
            vu_copy(dest, (void *)arg->position);
            *((OrderedResourceDescriptorRoot **)(((u8 *)dest) + 0x20)) = D_004279D4[arg->table_slot];
            *((u32 *)(((u8 *)dest) + 0x28)) = 0x03001000u + arg->table_slot * 32u;
        }
    }
}
