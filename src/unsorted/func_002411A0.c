#include "m2c_prelude.h"

typedef struct {
    u8 unknown00[0x18];
    void *bars[2][7];
    void *fills[2][7];
} BarTable;

typedef struct {
    u8 unknown00[0x1C];
    BarTable *bars;
} Resource;

typedef struct {
    u8 unknown0000[0x1110];
    u8 *textures;
    Resource *resource;
} Work;

typedef struct {
    s32 unknown00;
    s32 flags;
    u8 unknown08[0x50];
} Record;

extern Work *D_00427A04;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void set_render_dispatch_mode(s32);
extern void func_00240CB0(s32, s32, s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *, Record *, f32);
extern void render_record_if_active(Record *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_record(void *node, Record *record)
{
    build_render_record_from_timeline(node, record, 0.0f);
    pop_render_state_record();
    record->flags |= 0x18;
    render_record_if_active(record);
}

void func_002411A0(s32 side, s32 value, s32 lost, s32 maximum)
{
    Work *work = D_00427A04;
    s32 rest;
    s32 i;
    s32 start;
    s32 over;
    s32 is_over;
    s32 count;
    s32 j;
    s32 bar;
    s32 bars;
    Record record;

    bars = value / 1000;
    rest = value % 1000;
    if (rest != 0)
        bars++;
    over = lost - (1000 - rest);
    is_over = over > 0;
    if (rest == 0)
        rest = 1000;
    if (value == 0) {
        for (i = 0; i < 2; i++) {
            switch (i) {
            case 0:
                if (is_over)
                    start = 1000;
                else
                    start = lost;
                bar = 0;
                break;
            case 1:
                if (is_over)
                    start = over;
                else
                    start = 0;
                bar = 0;
                break;
            }
            func_00240CB0(side, start, bar);
        }
        return;
    }
    set_render_dispatch_mode(1);
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            if (bars == 1) {
                start = 0;
            } else {
                bar = bars - 1;
                start = 990;
                bar += 7;
            }
            break;
        case 1:
            if (lost == 0) {
                start = 0;
            } else {
                if (is_over)
                    start = 1000;
                else
                    start = rest + lost;
                bar = 0;
            }
            break;
        case 2:
            start = rest;
            bar = bars;
            break;
        }
        func_00240CB0(side, start, bar);
    }
    if (over > 0) {
        i = over / 1000;
        do {
            func_00240CB0(side, i > 0 ? 1000 : over, 0);
            i--;
            over -= 1000;
        } while (over > 0);
    }
    use_textures(work->textures, 0x4010000);
    count = maximum / 1000;
    if (maximum % 1000 != 0)
        count++;
    for (j = 0; j < count; j++) {
        push_render_state_record(0);
        draw_record(work->resource->bars->bars[side & 1][j], &record);
        if (j < bars) {
            push_render_state_record(0);
            draw_record(work->resource->bars->fills[side][j], &record);
        }
    }
    set_render_dispatch_mode(0);
}
