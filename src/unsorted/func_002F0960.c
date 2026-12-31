#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Position;

typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width;
    s16 height;
} Texture;

typedef struct Textures {
    u8 unknown_00[0x14];
    s32 offsets;
    s32 first;
} Textures;

typedef struct Files {
    Textures *textures;
} Files;

extern u8 g_mode_vu_render_state_context_003A7000[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void set_resource_translation_context(Textures *, s32);
extern void func_00137930(s32, Vector4 *, s32, u64, u64);
extern void append_vu_render_record(Position *, Position *);
extern void flush_render_packet_batch(void);

static inline Texture *get_texture(Textures *textures, s32 id)
{
    s32 *offsets = (s32 *)(textures->offsets + (s32)textures);
    return (Texture *)((s32)textures + offsets[id - textures->first]);
}

/* Draws picture 6 centred with a given opacity, like func_002F0BA0. */
void func_002F0960(Files *files, f32 alpha)
{
    Position position = {0.0f, 0.0f, 0.0f, 1.0f};
    Position coordinate = {0.0f, 0.0f, 1.0f, 0.0f};
    Vector4 color = {1.0f, 1.0f, 1.0f, 0.0f};
    Texture *texture;
    color.color.a = alpha;
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    set_resource_translation_context(files->textures, 0x1000);
    /* The self-assignment changes nothing here, but the original's registers
     * only come out with it. */
    texture = texture;
    texture = get_texture(files->textures, 6);
    func_00137930(0x40000E24, &color, 6, 0x44, 5);
    position.x = 300.0f - texture->width / 2.0f;
    position.y = 225.0f - texture->height / 2.0f;
    coordinate.x = 0.5f;
    coordinate.y = 0.5f;
    append_vu_render_record(&position, &coordinate);
    position.x = 300.0f + texture->width / 2.0f;
    position.y = 225.0f + texture->height / 2.0f;
    coordinate.x = texture->width - 0.5f;
    coordinate.y = texture->height - 0.5f;
    append_vu_render_record(&position, &coordinate);
    flush_render_packet_batch();
    pop_vu_register_states(1);
}
