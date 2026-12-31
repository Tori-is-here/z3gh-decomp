#include "m2c_prelude.h"

typedef struct FileRequest {
    u8 unknown_00[4];
    s16 state;
} FileRequest;

typedef struct Loader {
    s32 file;
    u8 unknown_04[0x10];
    FileRequest *request;
    s32 resource;
} Loader;

typedef struct Ground {
    u8 unknown_00[0xC];
    f32 height;
} Ground;

typedef struct Character {
    u8 unknown_0000[0x44];
    f32 height;
    u8 unknown_0048[0xB70 - 0x48];
    s32 action;
    u8 unknown_0B74[0xBA8 - 0xB74];
    s32 slot;
    u8 unknown_0BAC[0xBB4 - 0xBAC];
    Ground *ground;
    u8 unknown_0BB8[0xC64 - 0xBB8];
    s32 is_finished;
    s32 frame;
    u8 unknown_0C6C[0xCB4 - 0xC6C];
    s16 step;
    s16 unknown_0CB6;
    u8 unknown_0CB8[0x1360 - 0xCB8];
    u8 effects[0x44];
    s16 unknown_13A4;
    u8 unknown_13A6[0x1848 - 0x13A6];
    f32 offset;
    u8 unknown_184C[0x1868 - 0x184C];
    s32 flags;
    u8 unknown_186C[0x1DB8 - 0x186C];
    void *contexts[16];
    Loader loaders[1];
    u8 unknown_1E14[0x1FF9 - 0x1E14];
    s8 is_airborne;
    u8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC[0x2004 - 0x1FFC];
    s8 unknown_2004;
    u8 unknown_2005;
    s8 unknown_2006;
} Character;

extern void (*const D_0041FAD0[])();
extern void advance_character_frame_state_with_unit_scale(Character *, s32);
extern void reset_character_animation_action_state(Character *);
extern s32 is_character_resource_context_ready(void *);
extern void set_character_animation_transform(Character *);
extern s32 select_character_render_action_callback(Character *);
extern s32 select_character_render_callback_from_animation_state(Character *);
extern void record_character_animation_status_event(s32, Character *);
extern void func_001AD910(void *);
extern void enqueue_character_animation_state_value(Character *, s32);

static inline s32 get_context_status(Character *character, s32 slot)
{
    if (character->contexts[slot] == 0)
        return 1;
    return is_character_resource_context_ready(character->contexts[slot]) ? 2 : 0;
}

static inline s32 get_file_status(Character *character, s32 slot)
{
    Loader *loader = &character->loaders[slot];
    if (loader->file != 0 || loader->request == 0)
        return 1;
    return loader->request->state == 3 ? 2 : 0;
}

static inline s32 get_slot_status(Character *character, s32 slot)
{
    s32 context = get_context_status(character, slot);
    s32 file;
    if (context == 0)
        return 0;
    file = get_file_status(character, slot);
    if (file == 0)
        return 0;
    return file < context ? context : file;
}

static inline void next_action(Character *character, s32 step)
{
    character->action += 8;
    reset_character_animation_action_state(character);
    character->step = step;
}

static inline s32 select_action(Character *character)
{
    if (character->unknown_13A4 > -1)
        return select_character_render_action_callback(character);
    return select_character_render_callback_from_animation_state(character);
}

/* Changes into another form: waits for the files, then starts the action that follows. */
void func_001B3C90(Character *character)
{
    s32 action;
    advance_character_frame_state_with_unit_scale(character, 0);
    switch (character->step) {
    case 0:
        if (character->is_finished != 0)
            next_action(character, 1);
        break;
    case 1:
        if (character->frame >= 3 && get_slot_status(character, character->slot) != 0)
            next_action(character, 2);
        break;
    case 2:
        if (character->is_finished == 0)
            return;
        character->flags = 1;
        if (character->is_airborne &&
            character->height - character->ground->height - character->offset <= 0.0f) {
            character->is_airborne = 0;
            character->flags |= 8;
        }
        set_character_animation_transform(character);
        action = select_action(character);
        if (action == 0)
            character->step = 1;
        else
            character->step = 0;
        character->unknown_2004 = 1;
        character->unknown_1FFB = 1;
        if (action != 0xF)
            character->unknown_0CB6 = 0;
        character->unknown_2006 = 0;
        D_0041FAD0[action](character);
        record_character_animation_status_event(1, character);
        func_001AD910(character->effects);
        enqueue_character_animation_state_value(character, -2);
        break;
    }
}
