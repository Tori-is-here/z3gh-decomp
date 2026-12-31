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

typedef struct Character {
    u8 unknown_0000[0x1DB8];
    void *contexts[16];
    Loader loaders[1];
} Character;

extern s32 is_character_resource_context_ready(void *);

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

s32 character_render_slot_status(Character *character, s32 slot)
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
