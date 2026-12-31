#include "m2c_prelude.h"

typedef struct View {
    u8 unknown_00[0x30];
    f32 x, y;
} View;

typedef struct Board {
    u8 unknown_00[0x44];
    View *view;
} Board;

extern Board *D_00428554;
extern f32 D_00411CE0[4];
extern void func_00309E10(f32 left, f32 right, f32 y);
extern void func_00309FC0(f32 x, f32 top, f32 bottom);

static inline void get_place(s32 levels, s32 depth, s32 index, f32 *x, f32 *y)
{
    f32 left = ((1 << levels) - 1) * 100 + 400 + levels * 5;
    f32 top = 50.0f + ((levels + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - depth * 100;
    for (i = 1; i <= depth; i++)
        left += 0.5f * (f32)((1 << (i - 1)) * 100);
    if (x)
        *x = 200.0f + left + ((1 << depth) * 100) * (index >> depth);
}

static inline void move_place(f32 *x, f32 *y)
{
    View *view = D_00428554->view;

    *x += D_00411CE0[0];
    *y += D_00411CE0[1];
    *x -= view->x;
    *y -= view->y;
}

/* Draws the lines of the tournament tree. */
void func_0030A160(s32 levels)
{
    s32 depth;
    s32 i;
    f32 x;
    f32 y;

    for (depth = 0; depth < levels; depth++) {
        for (i = 0; i < 1 << (levels - depth); i++) {
            get_place(levels, depth, i * (1 << depth), &x, &y);
            move_place(&x, &y);
            func_00309FC0(x, y - 100.0f, y);
            if (i & 1)
                func_00309E10(x - (1 << depth) * 100, x, y - 100.0f);
        }
    }
    get_place(levels, levels, 0, &x, &y);
    move_place(&x, &y);
    func_00309FC0(x, y - 100.0f, y);
}
