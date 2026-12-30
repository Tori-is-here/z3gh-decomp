#include "m2c_prelude.h"
#include "vu_inline.h"

typedef union EventPosition {
    u128 alignment;
    f32 xyz[4];
} EventPosition;

typedef struct SideSceneEvent {
    EventPosition position; u8 reserved10[0x10]; s32 index;
    u8 reserved24[8];
    u32 flags;
    s16 base_id;
    s16 next_id;
    u8 reserved34[12];
} SideSceneEvent;

extern u8 *D_00427A54;
extern u8 *D_00427A5C;
extern s8 D_00428074;
extern u8 *D_00428160;

extern void *memset_00125858(void *, s32, u32);
extern void func_00245470(u8 *);

static inline f32 frame_step(void) { if (D_00428160 != 0) { return *((f32 *) (D_00428160 + 0x8930)); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
void func_002452E0(s32 index)
{
    SideSceneEvent event;
    u32 side_offset;
    const u8 *bank;
    u8 *side;
    u8 *initial_scene;
    u8 *actor;
    s32 gate;
    f32 tick;
    f32 limit;
    side_offset = ((u32)index) << 7;
    bank = D_00427A54;
    initial_scene = D_00428160;
    actor = initial_scene + ((u32)index) * 0x2030u + 0x830;
    side = ((u8 *)bank) + side_offset;
    if (initial_scene) {
        gate = *((s16 *)(initial_scene + 0x8984));
    } else {
        gate = 0;
        side_offset = ((u32)index) << 7;
    }
    if ((gate == 0 || *((s16 *)(D_00427A5C + 0x91A)) != 0) && !(*((f32 *)(actor + 0x17C0)) <= 0.0f) &&
        !(*((u32 *)(side + 0x2C)) & 1u)) {
        *((f32 *)(side + 0x7C)) += frame_step();
        if (!(*((f32 *)(side + 0x7C)) < 10.0f * frame_step())) {
            memset_00125858(&event, 0, sizeof(event));
            {
                vu_copy(&event.position, (void *)(*((const EventPosition **)(side + 0x20))));
            }
            event.next_id = 0x16;
            event.flags = 0x800;
            event.index = index;
            event.base_id = 0;
            func_00245470((u8 *)(&event));
            *((f32 *)(side + 0x7C)) = 0.0f;
        }
    }
}
