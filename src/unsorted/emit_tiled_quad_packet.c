#include "m2c_prelude.h"
typedef struct GsVertex { s16 x; s16 y; s32 z; u64 address; } GsVertex;
typedef struct TextureSize { u8 unknown_00[0x10]; s16 width; s16 height; } TextureSize;
typedef struct Textures { u8 unknown_00[0x14]; s32 offsets; s32 first; } Textures;
extern GsVertex *D_00427EA8;
extern s32 D_00427F10, D_00427F14, D_00427F18;
extern Textures *D_00428010;
extern f32 D_00428090;
extern u32 D_00428094, D_00428098;
extern f32 D_004346E0[], D_004346EC[], D_00434700[], D_00434704[];
extern void func_00137930(s32, f32 *, s32, u64, u64);
extern void flush_render_packet_batch(void);
static inline TextureSize *get_texture(Textures *textures, s32 id)
{
    s32 *offsets = (s32 *)(textures->offsets + (s32)textures);

    return (TextureSize *)((s32)textures + offsets[id - textures->first]);
}
static inline void count_vertices(s32 count)
{
    D_00427F10 += count;
    D_00427F14 += count;
    D_00427F18 += count;
}
void emit_tiled_quad_packet(s32 mode, f32 *color, s32 texture, u64 filter, u64 blend, f32 depth)
{
    TextureSize *size;
    s32 u0;
    s32 u1;
    s32 v0;
    s32 step;
    s32 v1;
    GsVertex *vertex;
    s32 z;
    s32 count;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;

    func_00137930(mode, color, texture, filter, blend);
    vertex = D_00427EA8;
    if (depth > D_004346E0[0])
        z = D_00434700[0] / depth + D_00434704[0];
    else
        z = D_004346EC[0];
    left = (0x800 - (D_00428094 >> 1)) << 4;
    right = left + 0x400;
    top = (0x800 - (D_00428098 >> 1)) << 4;
    bottom = (0x800 + (D_00428098 >> 1)) << 4;
    count = D_00428094 >> 6;
    if (mode & 0x20) {
        count_vertices(count * 4);
        if (texture != -1) {
            size = get_texture(D_00428010, texture);
            step = (size->width / count) << 4;
            v1 = (size->height << 4) + 8;
        } else {
            step = 0x400;
            v1 = ((s32)D_00428090 << 4) + 8;
        }
        u0 = 8;
        u1 = step + 8;
        v0 = 8;
        while (count--) {
            vertex[0].x = u0;
            vertex[0].y = v0;
            vertex[0].address = 3;
            vertex[1].x = left;
            vertex[1].y = top;
            vertex[1].z = z;
            vertex[1].address = 5;
            vertex[2].x = u1;
            vertex[2].y = v1;
            vertex[2].address = 3;
            vertex[3].x = right;
            vertex[3].y = bottom;
            vertex[3].z = z;
            vertex[3].address = 5;
            left = right;
            right += 0x400;
            u0 = u1;
            u1 += step;
            vertex += 4;
        }
    } else {
        count_vertices(count * 2);
        while (count--) {
            vertex[0].x = left;
            vertex[0].y = top;
            vertex[0].z = z;
            vertex[0].address = 5;
            vertex[1].x = right;
            vertex[1].y = bottom;
            vertex[1].z = z;
            vertex[1].address = 5;
            left = right;
            right += 0x400;
            vertex += 2;
        }
    }
    D_00427EA8 = vertex;
    flush_render_packet_batch();
}
