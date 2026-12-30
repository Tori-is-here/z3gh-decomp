#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 x; f32 y; f32 z; f32 w; } Vector __attribute__((aligned(16)));
typedef struct Size { u8 unknown_00[0x10]; s16 width; s16 height; } Size;
typedef struct Textures { u8 unknown_00[0x14]; s32 offsets; s32 first; } Textures;
typedef struct Joint { u8 unknown_00[0x1C]; Vector *position; } Joint;
typedef struct Skeleton { u8 unknown_00[4]; Joint *joint; } Skeleton;
typedef struct Screen { u8 unknown_000[0x1A8]; Skeleton *skeleton; } Screen;
typedef struct Holder { u8 unknown_00[0x1C]; Screen *screen; } Holder;
typedef struct Mode { u8 unknown_000[0x14C]; Holder *holder; u8 unknown_150[8]; Textures *textures; u8 unknown_15C[0x12C]; s32 icon; } Mode;
extern Mode *g_mode_reset_word_004284DC;
extern void func_00137930(s32, f32 *, s32, u64, u64);
extern void append_vu_render_record(Vector *, Vector *);
extern void flush_render_packet_batch(void);
static inline Size *get_texture(Textures *textures, s32 id)
{
    s32 *offsets = (s32 *)(textures->offsets + (s32)textures);
    return (Size *)((s32)textures + offsets[id - textures->first]);
}
void func_002C2E70(void)
{
    Vector position;
    Vector coordinate;
    Size *size;
    f32 width;
    f32 height;
    vu_copy(&position, g_mode_reset_word_004284DC->holder->screen->skeleton->joint->position);
    size = get_texture(g_mode_reset_word_004284DC->textures, g_mode_reset_word_004284DC->icon + 27);
    width = size->width;
    height = size->height;
    func_00137930(0x40000C24, 0, g_mode_reset_word_004284DC->icon + 27, 0x44, 5);
    position.x -= width;
    position.y -= 0.5f * height;
    position.z -= 10.0f;
    coordinate.x = 0.0f;
    coordinate.y = 0.0f;
    coordinate.z = 1.0f;
    coordinate.w = 1.0f;
    append_vu_render_record(&position, &coordinate);
    position.x += width;
    position.y += height;
    coordinate.x = width;
    coordinate.y = height;
    append_vu_render_record(&position, &coordinate);
    flush_render_packet_batch();
}
