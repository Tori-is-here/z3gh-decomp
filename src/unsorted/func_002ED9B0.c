#include "m2c_prelude.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2E4030.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Position {
    f32 x, y, z, w;
} Position;

extern f32 func_0012F140(s32);
extern f32 func_0012F190(s32);
extern void func_00135140(s32, u32, Vector4 *, s32, u64, u64);
extern void func_001367F0(Position *, Vector4 *, Position *);
extern void flush_render_packet_batch(void);

/* A disc of 16 slices. */
void func_002ED9B0(void)
{
    Position position = {0.0f, 0.0f, 0.0f, 1.0f};
    Position coordinate = {0.0f, 0.0f, 1.0f, 0.0f};
    Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
    s32 second, first, i;

    for (i = 0; i < 16.0f; i++) {
        func_00135140(1, 0x100C36, NULL, -1, 0x44, 5);
        second = (i << 16) / 16.0f;
        first = ((i + 1) << 16) / 16.0f;
        position.x = 0.0f;
        position.y = 0.0f;
        coordinate.x = 0.43359375f;
        coordinate.y = 0.43359375f;
        color.v[3] = 1.0f;
        func_001367F0(&position, &color, &coordinate);
        position.x = 160.0f * func_0012F190(first);
        position.y = 160.0f * func_0012F140(first);
        coordinate.x = 0.43359375f + 0.43359375f * (160.0f / 230.0f) * func_0012F190(first + 0x8000);
        coordinate.y = 0.43359375f + 0.43359375f * (160.0f / 230.0f) * func_0012F140(first + 0x8000);
        color.v[3] = 1.0f;
        func_001367F0(&position, &color, &coordinate);
        position.x = 160.0f * func_0012F190(second);
        position.y = 160.0f * func_0012F140(second);
        coordinate.x = 0.43359375f + 0.43359375f * (160.0f / 230.0f) * func_0012F190(second + 0x8000);
        coordinate.y = 0.43359375f + 0.43359375f * (160.0f / 230.0f) * func_0012F140(second + 0x8000);
        func_001367F0(&position, &color, &coordinate);
        position.x = 230.0f * func_0012F190(first);
        position.y = 230.0f * func_0012F140(first);
        coordinate.x = 0.43359375f + 0.43359375f * func_0012F190(first + 0x8000);
        coordinate.y = 0.43359375f + 0.43359375f * func_0012F140(first + 0x8000);
        color.v[3] = 1.0f;
        func_001367F0(&position, &color, &coordinate);
        position.x = 230.0f * func_0012F190(second);
        position.y = 230.0f * func_0012F140(second);
        coordinate.x = 0.43359375f + 0.43359375f * func_0012F190(second + 0x8000);
        coordinate.y = 0.43359375f + 0.43359375f * func_0012F140(second + 0x8000);
        func_001367F0(&position, &color, &coordinate);
        flush_render_packet_batch();
    }
}
