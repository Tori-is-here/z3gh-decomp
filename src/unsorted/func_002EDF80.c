#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Position {
    f32 x, y, z, w;
} Position;

typedef struct Files {
    s32 unknown_000;
    u8 *textures;
} Files;

extern const u8 D_00426D50[];
extern void set_resource_translation_context(u8 *, s32);
extern f32 func_0012F140(s32);
extern f32 func_0012F190(s32);
extern void func_00135140(s32, u32, Vector4 *, s32, u64, u64);
extern void func_001367F0(Position *, Vector4 *, Position *);
extern void flush_render_packet_batch(void);

/* A disc of 16 slices. */
void func_002EDF80(Files *files, s16 index)
{
    Position position = {0.0f, 0.0f, 0.0f, 1.0f};
    Position coordinate = {0.0f, 0.0f, 1.0f, 0.0f};
    Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
    s32 second, first, i;

    set_resource_translation_context(files->textures, 0x7000);
    for (i = 0; i < 16.0f; i++) {
        func_00135140(1, 0x100C36, NULL, D_00426D50[index], 0x44, 5);
        second = (i << 16) / 16.0f;
        first = ((i + 1) << 16) / 16.0f;
        position.x = 0.0f;
        position.y = 0.0f;
        coordinate.x = 0.294921875f;
        coordinate.y = 0.294921875f;
        color.v[3] = 1.0f;
        func_001367F0(&position, &color, &coordinate);
        position.x = 160.0f * func_0012F190(first);
        position.y = 160.0f * func_0012F140(first);
        coordinate.x = 0.294921875f + 0.294921875f * (160.0f / 230.0f) * func_0012F190(first + 0x8000);
        coordinate.y = 0.294921875f + 0.294921875f * (160.0f / 230.0f) * func_0012F140(first + 0x8000);
        color.v[3] = 1.0f;
        func_001367F0(&position, &color, &coordinate);
        position.x = 160.0f * func_0012F190(second);
        position.y = 160.0f * func_0012F140(second);
        coordinate.x = 0.294921875f + 0.294921875f * (160.0f / 230.0f) * func_0012F190(second + 0x8000);
        coordinate.y = 0.294921875f + 0.294921875f * (160.0f / 230.0f) * func_0012F140(second + 0x8000);
        func_001367F0(&position, &color, &coordinate);
        position.x = 230.0f * func_0012F190(first) - 2.0f;
        position.y = 230.0f * func_0012F140(first) - 2.0f;
        coordinate.x = 0.294921875f + 0.294921875f * func_0012F190(first + 0x8000);
        coordinate.y = 0.294921875f + 0.294921875f * func_0012F140(first + 0x8000);
        color.v[3] = 1.0f;
        func_001367F0(&position, &color, &coordinate);
        position.x = 230.0f * func_0012F190(second) - 2.0f;
        position.y = 230.0f * func_0012F140(second) - 2.0f;
        coordinate.x = 0.294921875f + 0.294921875f * func_0012F190(second + 0x8000);
        coordinate.y = 0.294921875f + 0.294921875f * func_0012F140(second + 0x8000);
        func_001367F0(&position, &color, &coordinate);
        flush_render_packet_batch();
    }
}
