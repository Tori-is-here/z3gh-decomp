#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Position {
    f32 x, y, z, w;
} Position;

typedef struct PlaybackSlot {
    u8 unknown_000[0x38];
    u64 texture;
    u8 unknown_040[0xD0];
} PlaybackSlot;

extern s32 D_0042857C;
extern PlaybackSlot sofdec_playback_slots[];
extern s32 func_00143F40(s32);
extern f32 func_0012F140(s32);
extern f32 func_0012F190(s32);
extern void func_00137320(s32, u32, Vector4 *, s32, u64, u64);
extern void emit_transformed_render_vertex(Position *, Vector4 *, Position *);
extern void flush_render_packet_batch(void);

/* Draws the movie as a disc of 32 slices. */
void func_00319AB0(void)
{
    switch (func_00143F40(D_0042857C)) {
    case -1:
    case 0:
        return;
    }
    {
        Position position = {0.0f, 0.0f, 0.0f, 1.0f};
        Position coordinate = {0.0f, 0.0f, 1.0f, 0.0f};
        Vector4 color = {1.0f, 1.0f, 1.0f, 1.0f};
        s32 second, first, i;

        for (i = 0; i < 32; i++) {
            func_00137320(1, 0x40100C36, NULL, -1, 0x44, sofdec_playback_slots[D_0042857C].texture);
            second = (i << 16) / 32.0f;
            first = ((i + 1) << 16) / 32.0f;
            position.x = 300.0f;
            position.y = 133.0f;
            position.z = 3000.0f;
            coordinate.x = 112.0f;
            coordinate.y = 112.0f;
            color.v[3] = 1.0f;
            emit_transformed_render_vertex(&position, &color, &coordinate);
            position.x = 300.0f + 80.0f * func_0012F190(first);
            position.y = 133.0f + 80.0f * func_0012F140(first);
            coordinate.x = 112.0f + 104.0f * (80.0f / 112.0f) * func_0012F190(first);
            coordinate.y = 112.0f + 104.0f * (80.0f / 112.0f) * func_0012F140(first);
            color.v[3] = 1.0f;
            emit_transformed_render_vertex(&position, &color, &coordinate);
            position.x = 300.0f + 80.0f * func_0012F190(second);
            position.y = 133.0f + 80.0f * func_0012F140(second);
            coordinate.x = 112.0f + 104.0f * (80.0f / 112.0f) * func_0012F190(second);
            coordinate.y = 112.0f + 104.0f * (80.0f / 112.0f) * func_0012F140(second);
            emit_transformed_render_vertex(&position, &color, &coordinate);
            position.x = 300.0f + 112.0f * func_0012F190(first);
            position.y = 133.0f + 112.0f * func_0012F140(first);
            coordinate.x = 112.0f + 104.0f * func_0012F190(first);
            coordinate.y = 112.0f + 104.0f * func_0012F140(first);
            color.v[3] = 1.0f;
            emit_transformed_render_vertex(&position, &color, &coordinate);
            position.x = 300.0f + 112.0f * func_0012F190(second);
            position.y = 133.0f + 112.0f * func_0012F140(second);
            coordinate.x = 112.0f + 104.0f * func_0012F190(second);
            coordinate.y = 112.0f + 104.0f * func_0012F140(second);
            emit_transformed_render_vertex(&position, &color, &coordinate);
            flush_render_packet_batch();
        }
    }
}
