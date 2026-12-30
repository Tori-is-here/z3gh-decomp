#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"
typedef struct Position { f32 x; f32 y; f32 z; f32 w; } Position;
typedef struct Joint { u8 unknown_00[0x1C]; Position *position; } Joint;
typedef struct Skeleton { u8 unknown_00[4]; Joint *joint; } Skeleton;
typedef struct Screen { u8 unknown_00[0x18]; Skeleton *skeleton; } Screen;
typedef struct Holder { u8 unknown_00[0x1C]; Screen *screen; } Holder;
typedef struct Mode { u8 unknown_000[0x14C]; Holder *holder; u8 unknown_150[0x14C]; s32 stats[7]; } Mode;
typedef struct Offset { f32 x; f32 y; } Offset;
extern Mode *g_mode_reset_word_004284DC;
extern void func_00137320(s32, s32, Vector4 *, s32, u64, u64);
extern void func_00136E80(s32, s32, Vector4 *, u64);
extern void func_00138610(Position *);
extern void flush_render_packet_batch(void);
void func_002C2FD0(void)
{
    Position points[7];
    Vector4 fill = {0.4f, 1.0f, 0.6f, 0.2f};
    Vector4 line = {0.5f, 1.0f, 0.7f, 1.0f};
    Offset offsets[7] = {{0.0f, -62.0f}, {48.0f, -39.0f}, {60.0f, 16.0f}, {28.0f, 56.0f}, {-28.0f, 56.0f}, {-60.0f, 16.0f}, {-48.0f, -39.0f}};
    s32 i;
    Position *center;
    center = g_mode_reset_word_004284DC->holder->screen->skeleton->joint->position;
    func_00137320(2, 0x900, &fill, -1, 0x44, 0);
    func_00138610(center);
    for (i = 0; i < 7; i++) {
        s32 stat;
        f32 value;
        vu_copy(&points[i], center);
        stat = i % 7;
        value = g_mode_reset_word_004284DC->stats[stat];
        if (value > 20.0f)
            value = 20.0f;
        if (value < 0.0f)
            value = 0.0f;
        points[i].x += value * offsets[stat].x / 20.0f;
        points[i].y += value * offsets[stat].y / 20.0f;
        func_00138610(&points[i]);
    }
    func_00138610(&points[0]);
    flush_render_packet_batch();
    func_00136E80(1, 0x100, &line, 0x44);
    for (i = 0; i < 7; i++)
        func_00138610(&points[i]);
    func_00138610(&points[0]);
    flush_render_packet_batch();
}
