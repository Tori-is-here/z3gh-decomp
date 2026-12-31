#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x4E]; u8 *data; } Request;
typedef struct TextureSize { u8 unknown_00[0x10]; s16 width; s16 height; } TextureSize;
typedef struct Textures { u8 unknown_00[0x14]; s32 offsets; s32 first; } Textures;
typedef struct Slide { f32 value; f32 goal; f32 step; } Slide;
typedef struct Record {
    s32 unknown_00;
    s32 kind;
    u8 unknown_08[8];
    Textures *textures;
    s32 texture;
    s16 unknown_18;
    s16 unknown_1A;
    s32 unknown_1C;
    f32 position[4];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 coordinates[4];
    f32 color[4];
} Record;
typedef struct Loader {
    Request *request;
    Textures *textures;
    Record *record;
    u8 unknown_0C[2];
    u16 flags;
} Loader;
typedef struct Task { u8 unknown_00[0x1C]; TaskCallback callback; u8 unknown_20[0x10]; u8 work[0x20]; } Task;
extern Slide D_00543C70[];
extern f32 D_0042803C;
extern void release_pool_block(void *);
extern void release_file_request(Request *, s32);
extern s32 dispatch_registered_resource_format(void *);
extern void *memset(void *, s32, u32);
extern void append_render_queue_record(Record *);
extern void func_00285D30(void);
static inline TextureSize *get_texture(Textures *textures, s32 id)
{
    s32 *offsets = (s32 *)(textures->offsets + (s32)textures);

    return (TextureSize *)((s32)textures + offsets[id - textures->first]);
}
static inline void tint_record(Record *record, s16 side)
{
    if (D_00543C70[side].step) {
        D_00543C70[side].value += D_0042803C * D_00543C70[side].step;
        if (D_00543C70[side].step > 0.0f) {
            if (D_00543C70[side].value > D_00543C70[side].goal) {
                D_00543C70[side].value = D_00543C70[side].goal;
                D_00543C70[side].step = 0.0f;
            }
        } else if (D_00543C70[side].value < D_00543C70[side].goal) {
            D_00543C70[side].value = D_00543C70[side].goal;
            D_00543C70[side].step = 0.0f;
        }
    }
    record->color[0] = record->color[1] = record->color[2] = D_00543C70[side].value;
}
void func_00285EC0(Task *task)
{
    Loader *loader = (Loader *)task->work;
    TextureSize *size;
    s32 side;
    Record *record;

    if (loader->request->state != 3)
        return;
    if (loader->textures != 0)
        release_pool_block(loader->textures);
    loader->textures = (Textures *)loader->request->data;
    loader->request->data = 0;
    release_file_request(loader->request, 0);
    loader->request = 0;
    dispatch_registered_resource_format(loader->textures);
    size = get_texture(loader->textures, 0);
    side = (loader->flags & 1) != 0;
    record = loader->record;
    memset(record, 0, sizeof(Record));
    record->kind = 3;
    record->textures = loader->textures;
    record->texture = (s16)side + 0x8000;
    record->unknown_18 = 0;
    record->unknown_1A = 0;
    record->position[0] = side != 0 ? 560.0f : 48.0f;
    record->position[1] = 226.0f;
    record->position[2] = 4000.0f;
    record->position[3] = 1.0f;
    record->top = -176.0f;
    record->bottom = 176.0f;
    record->left = -144.0f;
    record->right = 144.0f;
    record->coordinates[1] = 0.0f;
    record->coordinates[0] = 0.0f;
    record->coordinates[2] = size->width;
    record->coordinates[3] = size->height;
    record->color[0] = 1.0f;
    record->color[1] = 1.0f;
    record->color[2] = 1.0f;
    record->color[3] = 0.0f;
    tint_record(loader->record, loader->flags & 1);
    append_render_queue_record(loader->record);
    set_task_callback(task, func_00285D30);
}
