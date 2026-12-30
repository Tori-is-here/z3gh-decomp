#include "m2c_prelude.h"

typedef struct AnimationEvent {
    s32 event;
    s32 entity;
} AnimationEvent;

typedef struct CollisionEventRequest {
    u8 reserved00[0x20];
    s32 resource;
    s32 event;
    u8 reserved18[0x18];
} CollisionEventRequest;

extern void func_002481B0(s32, CollisionEventRequest *);
typedef struct {
    u8 prefix[0x8974];
    u8 *entity[4];
} AnimationGlobals;

extern AnimationGlobals *g_render_data_base;

s32 func_001CC530(void *arg0, void *arg1)
{
    CollisionEventRequest request;
    AnimationEvent *source = *(AnimationEvent **)((u8 *)arg1 + 0x2C);
    s32 event = source->event;
    s32 index = source->entity;
    u8 *entity = g_render_data_base->entity[index];
    request.resource = *(s32 *)(entity + 0x1350);
    request.event = event;
    func_002481B0(0, &request);
    return 1;
}
