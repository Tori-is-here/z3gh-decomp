#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Corner {
    f32 at[2];
} Corner;

typedef struct Color {
    u8 r, g, b, a;
} Color;

typedef struct Box {
    f32 at[2];
    u8 unknown_98[0x18];
    f32 color[4];
    Color fog;
    s32 blend;
    u8 unknown_C8[8];
    s32 picture;
    u8 unknown_D4[0xC];
    f32 edges[3];
    u8 unknown_EC[4];
} Box;

typedef struct Boxes {
    u8 unknown_00[0x90];
    Box boxes;
} Boxes;

typedef struct Pictures {
    u8 unknown_00[0x10];
    s32 count;
} Pictures;

typedef struct Work {
    u8 unknown_0000[0x1118];
    Pictures *pictures[2];
} Work;

extern Work *D_00427A04;
extern u8 D_00541CE0[], D_00541DA4[], D_00541DB0[];
extern f32 D_00428280, D_00428284;
extern s32 D_00428308;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 func_0021EA20(s32);
extern void *func_0021EA70(s32);
extern void *func_0021EA50(s32);
extern s32 update_render_state_token_pair(s32, u32);
extern void set_resource_translation_context(void *, s32);
extern u32 update_gs_display_mode(u32);
extern void func_00137930(s32, f32 *, s32, s32, u64);
extern void append_vu_render_record(void *, void *);
extern void flush_render_packet_batch(void);
extern void append_render_packet_record(s32, s32);
extern void *memcpy(void *, const void *, u32);

static inline void get(f32 *x, f32 *y)
{
    if (x)
        *x = D_00428280;
    if (y)
        *y = D_00428284;
}

void func_0023F6C0(s32 side)
{
    Work *work = D_00427A04;
    f32 x, y;
    f32 position[4];
    f32 coordinate[4];
    f32 color[4];
    s32 state;
    s32 index;
    s32 flags;
    s32 fogged;
    s32 alpha;
    s32 i;
    Color *fog;
    index = func_0021EA20(side);
    func_0021EA70(index);
    func_0021EA50(index);
    flags = 0x40000124;
    fogged = 0;
    get(&x, &y);
    if (work->pictures[side] == 0)
        return;
    if (*(s32 *)(D_00541DB0 + side * 0x60) >= work->pictures[index]->count)
        return;
    state = update_render_state_token_pair(2, 0x3400F);
    vu_clear(position);
    vu_clear(coordinate);
    coordinate[2] = 1.0f;
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(work->pictures[index], (index << 12) + 0x4020000);
    fog = &((Boxes *)(D_00541CE0 + side * 0x60))->boxes.fog;
    if (fog->a > 0) {
        fogged = 1;
        flags |= 0x8000;
    }
    if (*(s32 *)(D_00541DA4 + side * 0x60) == 0) {
        flags |= 0x1000;
        alpha = 0;
    } else {
        flags |= 0x800;
        switch (*(s32 *)(D_00541DA4 + side * 0x60)) {
        case 1:
            alpha = 0x44;
            break;
        case 2:
            alpha = 0x48;
            break;
        case 3:
            alpha = 0x42;
            break;
        }
    }
    if (D_00428308 == 1)
        update_gs_display_mode(3);
    memcpy(color, ((Boxes *)(D_00541CE0 + side * 0x60))->boxes.color, 16);
    func_00137930(flags, color, *(s32 *)(D_00541DB0 + side * 0x60), alpha, 5);
    if (fogged)
        append_render_packet_record(fog->r | (fog->b << 16 | fog->g << 8), fog->a);
    {
        Corner corners[2] = {{0.0f, 0.0f}, {100.0f, 35.0f}};
        for (i = 0; i < 2; i++) {
            if (side & 1) {
                position[0] = x + (((Boxes *)(D_00541CE0 + side * 0x60))->boxes.at[0] - corners[i].at[0]);
                position[1] = y + (((Boxes *)(D_00541CE0 + side * 0x60))->boxes.at[1] + corners[i].at[1]);
                coordinate[0] = ((Boxes *)(D_00541CE0 + side * 0x60))->boxes.edges[2] - corners[i].at[0];
                coordinate[1] = ((Boxes *)(D_00541CE0 + side * 0x60))->boxes.edges[1] + corners[i].at[1];
            } else {
                position[0] = x + (((Boxes *)(D_00541CE0 + side * 0x60))->boxes.at[0] + corners[i].at[0]);
                position[1] = y + (((Boxes *)(D_00541CE0 + side * 0x60))->boxes.at[1] + corners[i].at[1]);
                coordinate[0] = ((Boxes *)(D_00541CE0 + side * 0x60))->boxes.edges[0] + corners[i].at[0];
                coordinate[1] = ((Boxes *)(D_00541CE0 + side * 0x60))->boxes.edges[1] + corners[i].at[1];
            }
            if (coordinate[0] < 0.0f) {
                position[0] -= coordinate[0];
                coordinate[0] = 0.0f;
            }
            append_vu_render_record(position, coordinate);
        }
    }
    flush_render_packet_batch();
    update_render_state_token_pair(2, state);
}
