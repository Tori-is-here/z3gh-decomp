#include "collision_surface_dispatch.h"
#include <stdint.h>
#include <string.h>

typedef void (*CollisionEventHandler)(int32_t, CollisionSurfaceEvent *, void *, uint32_t);
typedef struct { CollisionEventHandler slots[14]; } CollisionEventTable;
extern CollisionEventTable D_old_0044B750;
extern uint32_t D_004D27CC[4];
extern uint32_t func_00202730(float, float);
extern uint32_t func_001A7190(uint32_t, uint32_t);
extern uint32_t create_ordered_resource_record_with_children(uint32_t, uint32_t, uint32_t);
extern void func_0020C220(uint32_t, CollisionSurfaceEvent *, uint32_t);

void dispatch_collision_event_slot(int32_t scene_index, int32_t event_slot, CollisionSurfaceEvent *event,
                                   void *event_payload, uint32_t flags)
{
    uint32_t resource_record;
    if (flags == 0)
        flags |= func_00202730(event->context_position[0], event->context_position[2]);
    if (event_slot < 14) {
        int32_t table[14] = {2066320, 2066032, 2065552, 2065264, 2064368, 2063888, 2063408,
                             2062800, 2062448, 2061984, 2061664, 2061344, 2061024, 2060224};
        CollisionEventHandler handler = ((CollisionEventTable *)table)->slots[event_slot];
        if (handler)
            handler(scene_index, event, event_payload, flags);
    } else {
        uint32_t resource = func_001A7190(D_004D27CC[0], event_slot);
        if (((void *)resource) != 0)
            resource_record = create_ordered_resource_record_with_children(resource, 0x02000001, 0);
        if (!resource_record) {
            return;
        }
        func_0020C220(resource_record, event, 0);
    }
}
