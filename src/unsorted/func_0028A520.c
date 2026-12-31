#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Position {
    f32 x, y, z, w;
} Position;

typedef struct Movie {
    u8 unknown_00[0x30];
    s32 slot;
} Movie;

typedef struct Files {
    s32 unknown_000;
    u8 *textures;
    u8 unknown_008[0x228];
    Movie *movie;
    u8 unknown_234[0x50];
    f32 alpha;
} Files;

extern s32 func_00143F40(s32);
extern f32 func_0012F140(s32);
extern f32 func_0012F190(s32);
extern void func_00135140(s32, u32, Vector4 *, s32, u64, u64);
extern void func_001367F0(Position *, Vector4 *, Position *);
extern void flush_render_packet_batch(void);

/* A disc of 16 slices, solid in the middle and fading out towards the rim. */
void func_0028A520(Files *files)
{
    Position position = {0.0f, 0.0f, 0.0f, 1.0f};
    Position coordinate = {0.0f, 0.0f, 1.0f, 0.0f};
    Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
    s32 second, first, i;

    if (files->movie->slot < 0)
        return;
    switch (func_00143F40(files->movie->slot)) {
    case -1:
    case 0:
        return;
    }
    for (i = 0; i < 16.0f; i++) {
        func_00135140(1, 0x100C36, NULL, -1, 0x44, 5);
        second = (i << 16) / 16.0f;
        first = ((i + 1) << 16) / 16.0f;
        position.x = 0.0f;
        position.y = 0.0f;
        coordinate.x = 0.435546875f;
        coordinate.y = 0.435546875f;
        color.v[3] = files->alpha;
        func_001367F0(&position, &color, &coordinate);
        position.x = 160.0f * func_0012F190(first);
        position.y = 160.0f * func_0012F140(first);
        coordinate.x = 0.435546875f + 0.435546875f * (160.0f / 240.0f) * func_0012F190(first + 0x8000);
        coordinate.y = 0.435546875f + 0.435546875f * (160.0f / 240.0f) * func_0012F140(first + 0x8000);
        color.v[3] = 0.6f * files->alpha;
        func_001367F0(&position, &color, &coordinate);
        position.x = 160.0f * func_0012F190(second);
        position.y = 160.0f * func_0012F140(second);
        coordinate.x = 0.435546875f + 0.435546875f * (160.0f / 240.0f) * func_0012F190(second + 0x8000);
        coordinate.y = 0.435546875f + 0.435546875f * (160.0f / 240.0f) * func_0012F140(second + 0x8000);
        func_001367F0(&position, &color, &coordinate);
        position.x = 240.0f * func_0012F190(first);
        position.y = 240.0f * func_0012F140(first);
        coordinate.x = 0.435546875f + 0.435546875f * func_0012F190(first + 0x8000);
        coordinate.y = 0.435546875f + 0.435546875f * func_0012F140(first + 0x8000);
        color.v[3] = 0.0f;
        func_001367F0(&position, &color, &coordinate);
        position.x = 240.0f * func_0012F190(second);
        position.y = 240.0f * func_0012F140(second);
        coordinate.x = 0.435546875f + 0.435546875f * func_0012F190(second + 0x8000);
        coordinate.y = 0.435546875f + 0.435546875f * func_0012F140(second + 0x8000);
        func_001367F0(&position, &color, &coordinate);
        flush_render_packet_batch();
    }
}
