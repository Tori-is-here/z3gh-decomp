#include "m2c_prelude.h"

typedef struct Resource { u8 unknown_00[0x50]; u8 *data; } Resource;
typedef struct Request { u8 unknown_00[0x40]; Resource *resource; } Request;
typedef struct Motion { s32 unknown_00; void *factory; u8 unknown_08[0x490]; void *files[2]; } Motion;
typedef struct Context { u8 *owner; } Context;
typedef struct Object { Context *context; u8 unknown_004[0x25C]; Motion *motion; s32 unknown_264; u8 unknown_268[0x20]; u8 *data[2]; u8 *extra; Request *requests[2]; Request *extra_request; s32 unknown_2A0; u8 *model; u8 *animation; void *descriptor; Request *model_request; Request *animation_request; u8 unknown_2B8; s8 ready; u8 unknown_2BA; s8 entry; } Object;
extern char D_004260F8[];
extern void complete_character_resource_context(void *);
extern s32 find_motion_factory_entry(void *, const char *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void release_file_request(Request *, s32);
extern void populate_object_resource_match_indices(void *, u32, void *);
extern void *initialize_resource_descriptor(void *, void *);
extern void *create_motion_object(void *, u32, void *);
static inline void take_request(Request **slot, u8 **data)
{
    Request *request = *slot;

    *slot = (Request *)request->resource;
    *data = request->resource->data;
    dispatch_registered_resource_format(*data);
    request->resource = 0;
    release_file_request(request, 0);
}
void func_002A4CE0(Object *object)
{
    Motion *motion;
    s32 i;

    if (!object || object->ready)
        return;
    if (object->context) {
        motion = *(Motion **)(object->context->owner + 0x4C);
        complete_character_resource_context(object->context);
        object->entry = find_motion_factory_entry(motion->factory, D_004260F8);
    } else {
        if (object->model_request) {
            take_request(&object->model_request, &object->model);
            object->descriptor = initialize_resource_descriptor(object->model, 0);
            motion = create_motion_object(object->descriptor, 2, 0);
        }
        if (object->animation_request)
            take_request(&object->animation_request, &object->animation);
    }
    for (i = 0; i < 2; i++) {
        if (object->requests[i]) {
            take_request(&object->requests[i], &object->data[i]);
            motion->files[i] = 0;
            populate_object_resource_match_indices(motion, i + 11, object->data[i]);
        }
    }
    if (object->extra_request)
        take_request(&object->extra_request, &object->extra);
    object->motion = motion;
    object->ready = 1;
    object->unknown_264 = 0;
}
