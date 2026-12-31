#include "m2c_prelude.h"
typedef struct Context Context;
typedef struct Animation { u8 unknown_000[0x52C]; Context *context; u8 unknown_530[0x150]; } Animation;
typedef struct Actor {
    u8 unknown_0000[0x650];
    Animation first;
    Animation second;
    u8 unknown_1350[0xA68];
    Context *contexts[8];
    u8 unknown_1DD8[0x100];
    s32 load[5];
    void *load_request;
    s32 is_ready;
    void *request;
} Actor;
extern void release_file_request(void *, s32);
extern void release_file_work_reference(void *);
extern void release_character_resource_context(Context *);
extern void release_character_slot_component_request(Actor *, s32);
extern void select_character_animation_variant(Animation *, s32);
extern s32 refresh_character_animation_resource_binding(Animation *);
typedef struct Load { s32 state; s32 unknown_04; s32 unknown_08; s32 unknown_0C; s32 unknown_10; void *request; } Load;
typedef struct Work { s32 state; void *request; } Work;
static inline void unbind(Animation *animation)
{
    select_character_animation_variant(animation, -1);
    refresh_character_animation_resource_binding(animation);
}
void release_character_render_component_requests(Actor *actor)
{
    Load *load = (Load *)actor->load;
    Work *work = (Work *)&actor->is_ready;
    s32 i;

    if (load->state != 0) {
        release_file_work_reference(load->request);
        load->request = 0;
        load->state = 0;
        load->unknown_04 = 0;
        load->unknown_08 = 0;
        load->unknown_0C = 0;
        load->unknown_10 = 0;
    } else if (load->request != 0) {
        release_file_request(load->request, 0);
        load->request = 0;
    }
    if (work->state != 0) {
        release_file_work_reference(work->request);
        work->request = 0;
        work->state = 0;
    } else if (work->request != 0) {
        release_file_request(work->request, 0);
        work->request = 0;
    }
    for (i = 0; i < 8; i++) {
        if (actor->contexts[i] != 0) {
            if (actor->first.context == actor->contexts[i])
                unbind(&actor->first);
            if (actor->second.context == actor->contexts[i])
                unbind(&actor->second);
            release_character_resource_context(actor->contexts[i]);
            actor->contexts[i] = 0;
        }
        release_character_slot_component_request(actor, i);
    }
}
