#include "m2c_prelude.h"

typedef struct {
    s32 unknown_00;
    s32 sizes[4];
    u8 unknown_14[0x28];
    s32 total;
} ResourceConfig;

typedef struct {
    s32 value;
    s32 size;
} ResourceEntry;

typedef struct {
    u8 unknown_00[0x50];
    u8 *data;
} LoadedFile;

typedef struct {
    u8 unknown_00[0x40];
    LoadedFile *file;
} FileRequest;

typedef struct {
    u8 unknown_00[4];
    s32 second_size;
    s32 first_size;
    s32 second;
    s32 first;
    u8 unknown_14[0x10];
    s32 third_size;
    s32 third;
    u8 unknown_2C[4];
    void *request;
    u8 unknown_34[0x98];
} CharacterSlot;

typedef struct {
    u8 unknown_000[0x290];
    CharacterSlot slots[4];
} RenderData;

typedef struct {
    u8 unknown_00[0x30];
    s32 unknown_30;
    s32 unknown_34;
    s32 count;
} Task;

extern RenderData *g_render_data_base;
extern Task *D_004281C4;
extern const char D_00420CA0[];

extern void func_00144AC0(ResourceConfig *config);
extern void func_00145EE0(s32, s32, s32, s32, s32, s32);
extern void func_001EA2E0(void);
extern ResourceEntry *func_001A71D0(u8 *data, s32 index);
extern void dispatch_registered_resource_format(u8 *data);
extern void release_file_request(FileRequest *request, s32 mode);
extern Task *register_tcb(void (*callback)(void), s32, s32, s32, u32, const char *name);

void func_001EA820(void)
{
    ResourceConfig config;
    CharacterSlot *slot = g_render_data_base->slots;
    FileRequest *request;
    ResourceEntry *entry;
    Task *task;
    u8 *data;
    s32 i;

    if (D_004281C4 != 0) {
        return;
    }

    memset(&config, 0, sizeof(config));
    config.unknown_00 = 0;
    config.sizes[0] = 0x2D000;
    config.sizes[1] = 0x50000;
    config.sizes[2] = 0xD7000;
    config.total = 0x2D000;
    config.sizes[3] = 0x145000;
    func_00144AC0(&config);
    func_00145EE0(3, 3, 0x50A, 0x50A, 0, 0);

    for (i = 0; i < 4; i++, slot++) {
        request = slot->request;
        if (request != 0) {
            slot->request = request->file;
            data = request->file->data;
            dispatch_registered_resource_format(data);
            entry = func_001A71D0(data, 0);
            slot->first = entry->value;
            slot->first_size = entry->size;
            entry = func_001A71D0(data, 1);
            slot->second = entry->value;
            slot->second_size = entry->size;
            entry = func_001A71D0(data, 2);
            slot->third = entry->value;
            slot->third_size = entry->size;
            request->file = 0;
            release_file_request(request, 0);
        }
    }

    task = register_tcb(func_001EA2E0, 0, 0x4000, 0x20, 0x80000000, D_00420CA0);
    task->unknown_30 = 0;
    task->unknown_34 = 0;
    task->count = 4;
    D_004281C4 = task;
}
