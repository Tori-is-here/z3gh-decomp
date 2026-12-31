#include "m2c_prelude.h"

typedef struct Object {
    u8 unknown_000[0x46C];
    s32 resources[12];
} Object;
typedef struct Model {
    u8 unknown_00[0x4C];
    Object *object;
} Model;
typedef struct Component {
    Model *model;
    u8 *record;
} Component;
typedef struct Common {
    u8 unknown_000[0x478];
    void *resources[4];
} Common;
typedef struct Set {
    void *resources[7];
} Set;
typedef struct Character {
    u8 unknown_0000[0xB88];
    Common *common;
    u8 unknown_0B8C[0x122C];
    Component *components[18];
    Set sets[8];
    u8 unknown_1EE0[0x10];
    u32 effect;
} Character;
typedef struct Render {
    u8 unknown_000[0x814];
    void *resources[2];
} Render;
extern Render *g_render_data_base;
extern void *touch_collision_resource_key_7f(void);
extern void populate_object_resource_match_indices(Object *, s32, void *);
extern void func_001A76C0(void *, s32);
extern void func_001A76D0(void *, s32, u32);
static inline void set_resource(Object *object, s32 slot, void *resource)
{
    if (resource)
        populate_object_resource_match_indices(object, slot, resource);
}

void update_character_resource_component_bindings(Character *character, s32 number, Character *source)
{
    Render *render = g_render_data_base;
    Object *model_object;
    s32 i;
    s32 last;
    if (number < 0) {
        i = 0;
        last = 8;
    } else {
        i = number;
        last = number + 1;
    }
    if (source) {
        for (; i < last; i++) {
            if (character->components[i] && character->components[i]->model) {
                Object *object = character->components[i]->model->object;
                if (object) {
                    object->resources[2] = 0;
                    object->resources[8] = 0;
                    object->resources[9] = 0;
                    object->resources[10] = 0;
                    object->resources[11] = 0;
                    set_resource(object, 2, touch_collision_resource_key_7f());
                    set_resource(object, 8, source->common->resources[0]);
                    set_resource(object, 9, source->common->resources[1]);
                    set_resource(object, 10, source->common->resources[2]);
                    set_resource(object, 11, source->common->resources[3]);
                }
            }
        }
    } else {
        for (; i < last; i++) {
            if (character->components[i] && character->components[i]->model) {
                model_object = character->components[i]->model->object;
                if (model_object) {
                    model_object->resources[0] = 0;
                    model_object->resources[1] = 0;
                    model_object->resources[3] = 0;
                    model_object->resources[4] = 0;
                    model_object->resources[5] = 0;
                    model_object->resources[6] = 0;
                    model_object->resources[7] = 0;
                    populate_object_resource_match_indices(model_object, 0, render->resources[0]);
                    populate_object_resource_match_indices(model_object, 1, render->resources[1]);
                    populate_object_resource_match_indices(model_object, 3, character->sets[0].resources[0]);
                    populate_object_resource_match_indices(model_object, 4, character->sets[0].resources[1]);
                    populate_object_resource_match_indices(model_object, 7, character->sets[0].resources[2]);
                    set_resource(model_object, 5, character->sets[i].resources[0]);
                    set_resource(model_object, 6, character->sets[i].resources[1]);
                    if (character->components[i]->record) {
                        u8 *record = character->components[i]->record + 0x20;
                        func_001A76C0(character->components[i]->record + 0x20, 0);
                        func_001A76D0(record, 0, character->effect);
                    }
                }
            }
        }
    }
}
