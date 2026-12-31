#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width;
    s16 height;
} Texture;

typedef struct Archive {
    u8 unknown_00[0x14];
    s32 table;
    s32 first;
} Archive;

typedef struct Entry {
    s16 unknown_00;
    s16 texture;
    s16 unknown_04[2];
} Entry;

typedef struct Node {
    u8 unknown_00[0x1C];
    void *data;
} Node;

typedef struct NodeList {
    u8 unknown_00[4];
    Node *node;
    u8 unknown_08[0xA8];
    struct NodeList *child;
} NodeList;

typedef struct Scene {
    u8 unknown_00[0x64];
    Node *model;
    Archive *textures;
    u8 unknown_6C[0x48];
    s32 index;
} Scene;

extern Scene *g_mode_reset_word_0042846C;
extern s8 D_004960D9[];
extern Entry D_0040D0D0[], D_0040CF80[];
extern void func_00137930(s32, f32 *, s32, u64, u64);
extern void append_vu_render_record(Vector *, Vector *);
extern void flush_render_packet_batch(void);

static inline Texture *get_texture(Archive *archive, s32 id)
{
    s32 *offsets = (s32 *)(archive->table + (s32)archive);
    return (Texture *)((u8 *)archive + offsets[id - archive->first]);
}

void func_002A15B0(void)
{
    Vector position;
    Vector coordinate;
    Entry *entries;
    Texture *texture;
    s32 id;
    f32 width;
    f32 height;

    vu_copy(&position, ((NodeList *)g_mode_reset_word_0042846C->model->data)->child->node->data);
    entries = D_004960D9[0] == 0 ? D_0040D0D0 : D_0040CF80;
    id = entries[g_mode_reset_word_0042846C->index].texture;
    texture = get_texture(g_mode_reset_word_0042846C->textures, id);
    width = texture->width;
    height = texture->height;
    func_00137930(0x40000C24, 0, id, 0x44, 5);
    position.x -= 0.5f * width;
    position.y -= 0.5f * height;
    position.z -= 10.0f;
    coordinate.x = 0.0f;
    coordinate.y = 0.0f;
    coordinate.z = 1.0f;
    coordinate.w = 1.0f;
    append_vu_render_record(&position, &coordinate);
    coordinate.x = width;
    coordinate.y = height;
    position.x += width;
    position.y += height;
    append_vu_render_record(&position, &coordinate);
    flush_render_packet_batch();
}
