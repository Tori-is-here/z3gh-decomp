#include "m2c_prelude.h"

typedef struct Resource {
    u8 unknown_00[0x50];
    s32 data;
} Resource;

typedef struct FileRequest {
    u8 unknown_00[0x40];
    Resource *resource;
} FileRequest;

typedef struct Task {
    u8 unknown_00[0x30];
    s32 position;
} Task;

typedef struct Entry {
    s8 slot;
    s8 visible;
    s16 model;
    s16 resource;
    s16 node;
} Entry;

typedef struct Menu {
    FileRequest *requests[4];
    Resource *resources[4];
    void *tasks[6];
    void *widgets[8];
    s32 models[2];
    s32 textures[2];
    Task *nodes[2];
    u8 unknown_070[0x1BC - 0x70];
    s8 character;
    s8 ready;
    u8 unknown_1BE[2];
    s32 priority;
    s32 group;
} Menu;

typedef struct Settings {
    u8 unknown_0000[0x11E4];
    s8 unlocked;
} Settings;

extern Menu *g_mode_reset_word_00428464;
extern Settings *D_0055ECC4[];
extern s32 release_file_request(FileRequest *, s32);
extern s32 dispatch_registered_resource_format(s32);
extern void func_002952A0(void **, s32 *, s32 *, Task **, Entry *, s32, s32, s32);
extern void func_00294FF0(void *, s32, s32);

static inline void take_file(s32 i)
{
    if (g_mode_reset_word_00428464->requests[i] != NULL) {
        g_mode_reset_word_00428464->resources[i] = g_mode_reset_word_00428464->requests[i]->resource;
        g_mode_reset_word_00428464->requests[i]->resource = NULL;
        release_file_request(g_mode_reset_word_00428464->requests[i], 0);
        g_mode_reset_word_00428464->requests[i] = NULL;
        dispatch_registered_resource_format(g_mode_reset_word_00428464->resources[i]->data);
    }
}

/* Takes the loaded files and creates the entries of a character list. */
void func_0029F740(void)
{
    s32 i;
    Entry *entry;
    for (i = 0; i <= 3; i++)
        take_file(i);
    g_mode_reset_word_00428464->models[0] = g_mode_reset_word_00428464->resources[0]->data;
    g_mode_reset_word_00428464->textures[0] = g_mode_reset_word_00428464->resources[1]->data;
    g_mode_reset_word_00428464->models[1] = g_mode_reset_word_00428464->resources[2]->data;
    g_mode_reset_word_00428464->textures[1] = g_mode_reset_word_00428464->resources[3]->data;
    g_mode_reset_word_00428464->ready = 1;
    {
        Entry entries[9] = {{4, 1, 1, 0, -1}};
        Entry *first = entries;
        if (g_mode_reset_word_00428464->character != -1)
            first->resource = 1;
        entry = first + 1;
        for (i = 0; i < 7; i++) {
            if (g_mode_reset_word_00428464->character != i) {
                if (D_0055ECC4[0]->unlocked & (1 << i)) {
                    entry->slot = i + 6;
                    entry->visible = 1;
                    entry->model = i + 2;
                    entry->resource = i + 3;
                    entry->node = -1;
                    entry++;
                }
            } else {
                entry->slot = i + 6;
                entry->visible = 1;
                entry->model = i + 2;
                entry->resource = i + 10;
                entry->node = -1;
                entry++;
            }
        }
        entry->slot = -1;
        func_002952A0(g_mode_reset_word_00428464->tasks, g_mode_reset_word_00428464->models,
                      g_mode_reset_word_00428464->textures, g_mode_reset_word_00428464->nodes, entries,
                      g_mode_reset_word_00428464->priority, g_mode_reset_word_00428464->group, 0x500000);
    }
    for (i = 0; i < 7; i++) {
        if (g_mode_reset_word_00428464->widgets[i] != NULL && g_mode_reset_word_00428464->character != i)
            func_00294FF0(g_mode_reset_word_00428464->widgets[i], 1,
                          g_mode_reset_word_00428464->nodes[1]->position + 0x20);
    }
}
