#include "m2c_prelude.h"

typedef struct File {
    u8 unknown_00[0x50];
    u8 *data;
} File;

typedef struct Request {
    u8 unknown_00[0x40];
    File *file;
} Request;

typedef struct Model {
    u8 *data;
    void *first;
    u8 unknown_08[4];
    void *second;
    void *third;
    Request *request;
} Model;

typedef struct Extra {
    u8 *data;
    Request *request;
} Extra;

typedef struct Slot {
    u8 unknown_00[0x24];
    s32 is_ready;
} Slot;

typedef struct Animation {
    u8 unknown_000[0x680];
} Animation;

typedef struct Character {
    u8 unknown_0000[0x650];
    Animation animations[2];
    u8 unknown_1350[0xA68];
    Slot *slots[8];
    u8 unknown_1DD8[0x100];
    u8 *data;
    void *first;
    u8 unknown_1EE0[4];
    void *second;
    void *third;
    Request *request;
    Extra extra;
} Character;

extern void dispatch_registered_resource_format(void *);
extern void *get_resource_header_entry(void *, s32);
extern void release_file_request(Request *, s32);
extern void update_character_slot_component_request(Character *, s32);
extern void complete_character_resource_context(Slot *);
extern void initialize_character_animation_slot_parameter_state(Character *, s32);
extern void update_character_resource_component_bindings(Character *, s32, s32);
extern void set_character_animation_parent_and_index(Animation *, Character *, s32);

void refresh_character_render_resource(Character *character)
{
    Model *model = (Model *)&character->data;
    Extra *extra = &character->extra;
    Request *request;
    s32 i;
    s32 j;

    request = model->request;
    if (request != 0) {
        model->request = (Request *)request->file;
        model->data = request->file->data;
        dispatch_registered_resource_format(model->data);
        request->file = 0;
        release_file_request(request, 0);
        model->first = get_resource_header_entry(model->data, 0);
        dispatch_registered_resource_format(model->first);
        model->second = get_resource_header_entry(model->data, 2);
        dispatch_registered_resource_format(model->second);
        model->third = get_resource_header_entry(model->data, 3);
    }
    request = extra->request;
    if (request != 0) {
        extra->request = (Request *)request->file;
        extra->data = request->file->data;
        dispatch_registered_resource_format(extra->data);
        request->file = 0;
        release_file_request(request, 0);
    }
    for (i = 0; i < 8; i++) {
        Slot *slot;

        update_character_slot_component_request(character, i);
        slot = character->slots[i];
        if (slot != 0 && slot->is_ready == 0) {
            complete_character_resource_context(slot);
            initialize_character_animation_slot_parameter_state(character, i);
            update_character_resource_component_bindings(character, i, 0);
        }
    }
    for (j = 0; j < 2; j++)
        set_character_animation_parent_and_index(&character->animations[j], character, j);
}
