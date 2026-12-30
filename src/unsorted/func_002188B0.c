#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vu_inline.h"

typedef struct EffectArgs {
    const f32 *position;
    const f32 *direction;
    u8 reserved_08[0x18];
    s16 effect_id, frame_id;
    u8 reserved_24[4];
    f32 speed;
} EffectArgs;

extern M2C_UNK *func_00217720(s32 selector, s64 kind);
extern void func_00214580(u8 *entry);
extern void func_00214B00(void *entry);
extern void *memset_00125858(void *destination, s32 value, u32 bytes);
extern f32 normalize_vector3_in_place(f32 direction[4]);
typedef struct Header { u8 pad[0x10]; s32 count; } Header;
typedef struct Request {
    u8 pad[0x40];
    struct Request *next;
    u8 pad44[0xC];
    Header *header;
} Request;
typedef struct State {
    u8 *resources[48];
    s32 descriptors[48];
    Request *request;
    Header *header;
} State;
extern State *D_004279D4;
extern u8 *D_00428160;
extern s8 D_00428074;

void func_002188B0(void *packet)
{
    EffectArgs *args = packet;
    u8 *entry = (u8 *)func_00217720(-1, 0x10);
    s32 id = *(&args->effect_id);
    f32 speed = *(&args->speed);
    if (entry != 0) {
        u8 *payload;
        OrderedResourceDescriptorRoot *resource;
        *((u32 *)(entry + 8)) = (u32)func_00214580;
        *((u32 *)(entry + 0xC)) = (u32)func_00214B00;
        payload = entry + 0x20;
        memset_00125858(payload, 0, 0x50);
        resource = (OrderedResourceDescriptorRoot *)D_004279D4->resources[id];
        if (resource != 0)
            *((OrderedResourceRecord **)(entry + 0x10)) =
                create_ordered_resource_record_with_children(resource, 0x04000002, 0);
        if (*((OrderedResourceRecord **)(entry + 0x10)) != 0) {
            f32 rate;
            vu_copy(payload, (void *)args->position);
            {
                const f32 *direction = args->direction;
                vu_copy(payload + 0x10, (void *)direction);
            }
            normalize_vector3_in_place((f32 *)(payload + 0x10));
            if (D_00428160 != 0)
                rate = *((f32 *)(D_00428160 + 0x8930));
            else
                rate = (D_00428074 != 3) ? (1.0f) : (1.2f);
            *((f32 *)(payload + 0x30)) = speed * rate;
            *((u8 **)(payload + 0x20)) = D_004279D4->resources[args->frame_id];
            *((u32 *)(payload + 0x28)) = args->frame_id * 0x20u + 0x03001000u;
        }
    }
}
