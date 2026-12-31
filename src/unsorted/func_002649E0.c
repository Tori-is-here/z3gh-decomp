#include "m2c_prelude.h"

typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Position;

typedef union Color {
    f32 v[4];

    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } position;

    struct {
        f32 r;
        f32 g;
        f32 b;
        f32 a;
    } color;
} Color __attribute__((aligned(16)));

#define PI 3.141592f

extern f32 D_004280AC, D_004280B0;
extern f32 D_00428378;
extern s32 D_00428348;
extern f32 *D_0040B9EC[];
extern f32 sinf(f32);
extern f32 cosf(f32);
extern void func_00134600(s32, s32);
extern void func_00137320(s32, s32, void *, s32, u64, u64);
extern void func_00138610(void *);
extern void func_00138290(void *, void *);
extern void emit_render_packet_state(s32);
extern void flush_render_packet_batch(void);
extern void emit_tiled_quad_packet(f32, s32, void *, s32, u64, u64);

static inline void vu_limit(void *dst, void *src, f32 limit)
{
    u32 bits;
    asm volatile {
        lqc2 vf1, 0(src)
        mfc1 bits, limit
        nop
        qmtc2.ni bits, vf2
        vminix.xyzw vf1, vf1, vf2x
        sqc2 vf1, 0(dst)
    }
}

/* Draws the glowing dragon ball with its stars. */
void func_002649E0(f32 time)
{
    Position position = {D_004280AC / 2.0f, D_004280B0 / 2.0f, 1.0f, 1.0f};
    Color color = {1.0f, 0.5f, 0.0f, 0.0f};
    f32 orbit;
    f32 star_cosine;
    f32 shift;
    f32 x;
    f32 y;
    s32 i;
    f32 size;
    f32 scale;
    s32 count;
    f32 angle;
    f32 glint_x;

    count = D_00428348;
    D_00428378 -= 2.0f * PI / 720.0f;
    if (time == 0.0f)
        return;
    if (count >= 12) {
        count -= 11;
        orbit = 224.0f * (1.0f - time);
        size = 900.0f * (2.0f * (PI * time)) / 360.0f;
        x = 320.0f + orbit * sinf(size);
        y = 224.0f + 0.94f * (orbit * cosf(size));
        scale = 1.4f;
    } else {
        x = 320.0f;
        y = 224.0f;
        scale = 1.0f;
    }
    func_00134600(0, 0);
    if (time != 1.0f) {
        s32 j;
        f32 reach;
        f32 across;
        f32 sine;
        f32 glint_y;
        f32 *points;
        f32 turned_x;
        f32 star_x;
        f32 star_y;
        f32 cosine;
        f32 rx;

        points = D_0040B9EC[count];
        if (count == 8) {
            color.v[0] = 1.0f;
            color.v[1] = 0.5f;
            color.v[2] = 0.0f;
            color.v[3] = 2.0f * time;
            if (!(color.v[3] <= 1.0f))
                color.v[3] = 1.0f;
            func_00137320(1, 0x900, &color, -1, 0x44, 0);
            for (i = 0; i < 16; i++) {
                rx = 1.5f * (*points++ * scale);
                reach = 1.5f * (*points++ * scale);
                position.x = x + rx * (1.0f - time);
                position.y = y + 0.94f * (reach * (1.0f - time));
                position.z = 1.0f;
                func_00138610(&position);
            }
            flush_render_packet_batch();
        } else {
            size = 1.5f * (scale * (*points++ * (1.0f - time)));
            for (j = 0; j < count; j++) {
                color.v[0] = 1.0f;
                color.v[1] = 0.5f;
                color.v[2] = 0.0f;
                color.v[3] = 2.0f * time;
                if (!(color.v[3] <= 1.0f))
                    color.v[3] = 1.0f;
                if (j != 0)
                    emit_render_packet_state(2);
                else
                    func_00137320(2, 0x900, &color, -1, 0x44, 0);
                rx = 1.5f * (points[0] * scale);
                reach = 1.5f * (points[1] * scale);
                points += 2;
                sine = sinf(D_00428378);
                cosine = cosf(D_00428378);
                turned_x = rx * cosine - reach * sine;
                reach = rx * sine + reach * cosine;
                star_x = x + turned_x * (1.0f - time);
                reach *= (1.0f - time);
                star_y = y + 0.94f * reach;
                position.x = star_x;
                position.y = star_y;
                position.z = 1.0f;

                func_00138610(&position);
                reach = size;
                cosine = 0.381966f * size;
                for (i = 0; i <= 10; i++) {
                    size = 260.0f * PI / 180.0f + 2.0f * (PI * i) / 10.0f;
                    sine = sinf(size);
                    star_cosine = cosf(size);
                    position.x = star_x + star_cosine * reach;
                    position.y = star_y + 0.94f * (sine * reach);

                    func_00138610(&position);
                    size = reach;
                    reach = cosine;
                    cosine = size;
                }
            }
            flush_render_packet_batch();
        }
        cosine = 551.0f * (1.0f - time);
        func_00137320(2, 0xC12, NULL, -1, 0x44, 0);
        color.v[0] = 1.0f;
        color.v[1] = 0.5f;
        color.v[2] = 0.0f;
        color.v[3] = time;
        position.x = x;
        position.y = y;
        position.z = 2.0f;

        func_00138290(&position, &color);
        color.v[0] = 1.0f;
        color.v[1] = 0.5f;
        color.v[2] = 0.1f;
        color.v[3] = 2.0f * time;
        if (!(color.v[3] <= 1.0f))
            color.v[3] = 1.0f;
        position.x += cosine;
        for (i = 0; i <= 64; i++) {
            reach = 2.0f * (PI * i) / 64.0f;
            angle = 225.0f * PI / 180.0f + reach;
            sine = sinf(angle);
            across = cosf(angle);
            across *= cosine;
            position.x = x + across;
            position.y = y + 0.94f * (sine * cosine);
            sine = 0.75f + 1.5f * (0.5f + 0.5f * cosf(reach));
            color.v[0] = sine;
            color.v[1] = 0.5f * sine;
            color.v[2] = 0.1f * sine;
            vu_limit(&color, &color, 1.0f);
            func_00138290(&position, &color);
        }
        flush_render_packet_batch();
        sine = 1.0f - time;
        cosine = 60.0f * sine * scale;
        func_00137320(2, 0xC12, NULL, -1, 0x48, 0);
        shift = 100.0f * (sine + sine * sine);
        shift *= scale;
        glint_x = x - shift;
        glint_y = y - 0.94f * shift;
        color.v[0] = 1.0f;
        color.v[1] = 1.0f;
        color.v[2] = 1.0f;
        color.v[3] = 2.0f * time;
        if (!(color.v[3] <= 1.0f))
            color.v[3] = 1.0f;
        position.x = glint_x;
        position.y = glint_y;
        position.z = 1.0f;

        func_00138290(&position, &color);
        color.v[3] = 0.5f * time;
        for (i = 0; i <= 32; i++) {
            angle = 225.0f * PI / 180.0f + 2.0f * (PI * i) / 32.0f;
            sine = sinf(angle);
            across = cosf(angle);
            across *= cosine;
            position.x = glint_x + across;
            position.y = glint_y + 0.94f * (sine * cosine);
            func_00138290(&position, &color);
        }
        flush_render_packet_batch();
    }
    if (D_00428348 >= 12) {
        color.v[0] = 1.0f;
        color.v[1] = 1.0f;
        color.v[2] = 1.0f;
    } else {
        color.v[0] = 0.0f;
        color.v[1] = 0.0f;
        color.v[2] = 0.0f;
    }
    color.v[3] = 1.0f;
    emit_tiled_quad_packet(3.0f, 0x900, &color, -1, 0x44, 0);
}
