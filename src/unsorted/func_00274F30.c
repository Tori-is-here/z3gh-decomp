#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct State {
    u8 unknown_000[0x4C];
    s32 points;
    s32 level;
    u8 unknown_054[0x588];
    s32 needed[0x30];
} State;

typedef struct Scroll {
    f32 x;
    f32 y;
} Scroll;

extern State *D_0042839C;
extern Scroll *D_004282C0;
extern f32 D_00427C28;
extern f32 D_0040BDD0[];
extern f32 D_0040BDE0[];
extern f32 D_0040BDF0[];
extern void func_00137930(s32, Vector4 *, s32, u64, u64);
extern void func_00138610(f32 *);
extern void flush_render_packet_batch(void);

static inline s32 get_needed(s32 level)
{
    return *(D_0042839C->needed + level);
}

static inline s32 find_next(s32 level)
{
    for (level++; level < 0x30; level++) {
        if (D_0042839C->needed[level] >= 0)
            return level;
    }
    return -1;
}

static inline void draw_top(Vector4 *color, s32 rows)
{
    f32 position[4];

    func_00137930(0x900, color, -1, 0x44, 0);
    vu_copy(position, D_0040BDD0);
    position[1] += D_004282C0->y;
    func_00138610(position);
    vu_copy(position, D_0040BDE0);
    position[1] = D_004282C0->y + (D_0040BDF0[1] + D_00427C28 * (rows + 1));
    func_00138610(position);
    flush_render_packet_batch();
}

static inline void draw_bottom(Vector4 *color, s32 rows)
{
    f32 position[4];

    func_00137930(0x900, color, -1, 0x44, 0);
    vu_copy(position, D_0040BDD0);
    position[1] = D_004282C0->y + (D_0040BDF0[0] + D_00427C28 * rows);
    func_00138610(position);
    vu_copy(position, D_0040BDE0);
    position[1] += D_004282C0->y;
    func_00138610(position);
    flush_render_packet_batch();
}

void func_00274F30(void)
{
    s32 level = D_0042839C->level;
    s32 points = D_0042839C->points;
    s32 first = get_needed(level) - points;
    s32 second;

    if (level < 0x2F) {
        second = get_needed(find_next(level)) - points;
        if (second > 9)
            second = 9;
    } else {
        second = 9;
    }
    {
        Vector4 color = {0.0f, 0.0f, 0.0f, 0.4f};

        if (first > 0)
            draw_top(&color, first);
        if (second < 9)
            draw_bottom(&color, second);
    }
}
