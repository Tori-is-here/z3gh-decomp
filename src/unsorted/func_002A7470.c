#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Viewport {
    s8 a, b, c, d;
    s16 x, y, width, height;
    u32 frame;
    u32 depth;
} Viewport;

typedef struct Sprite {
    s32 texture;
    u8 timer[0xDC];
} Sprite;

typedef struct Textures {
    u8 *resource;
    s32 unknown_04;
} Textures;

typedef struct Track {
    u8 unknown_00[0x2C];
} Track;

typedef struct Channel {
    u8 unknown_00[0x30];
} Channel;

typedef struct Sequencer {
    s32 unknown_00;
    s32 sprite_count;
    s32 unknown_08;
    s32 track_count;
    s32 front_count;
    u8 unknown_14[8];
    s32 selected;
    u8 unknown_20[0xC];
    s32 word;
    s32 step;
    s32 unknown_34;
    f32 frame_time;
    u8 unknown_3C[8];
    u8 is_tinted;
    u8 unknown_45[3];
    Sprite **sprites;
    s32 unknown_4C;
    Track **tracks;
    Textures *textures;
    s32 unknown_58;
    Channel *channels;
} Sequencer;

extern Sequencer *D_0042847C;
extern f32 D_0042808C, D_00428090, D_004280AC, D_004280B0;
extern u32 D_004280F8, D_00428114;
extern u32 func_00130E20(Viewport *, const f32 *);
extern u32 func_001312E0(u32, u32, u32, void *);
extern void func_00131DF0(void);
extern void func_00134600(s32, s32);
extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void func_002D7DD0(void *, f32, f32);
extern s32 func_002A5480(void);
extern void func_002A5730(Track *, f32);
extern void func_002A5830(Track *, Channel *);
extern void func_002A59F0(Track *, Channel *);
extern void func_002A5B10(Sequencer *);
extern void func_002A5DD0(void *, f32);
extern void func_002A6070(Sprite *, Textures *);
extern void set_render_runtime_word_00231E00(s32);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void flush_render_queue_records(void);

static inline void draw_sprite(Sequencer *sequencer, s32 step, s32 index)
{
    if (sequencer->textures[index].resource != 0) {
        func_002A5DD0(sequencer->sprites[step][index].timer, sequencer->frame_time);
        func_002A6070(&sequencer->sprites[step][index], &sequencer->textures[index]);
    }
}

static inline void begin_tint(void)
{
    Viewport viewport = {1, 0, 1, 1};

    viewport.x = D_0042808C;
    viewport.y = D_00428090;
    viewport.width = D_004280AC;
    viewport.height = D_004280B0;
    viewport.frame = D_00428114 >> 13;
    viewport.depth = D_004280F8 >> 13;
    func_00130E20(&viewport, 0);
    func_00134600(0, 0);
}

static inline void end_tint(void)
{
    Vector4 color = {1.0f, 0.9411765f, 0.5686275f, 1.0f};
    u64 tag = 0x80;
    u32 address;
    s32 tokens;

    address = func_001312E0(0, 0, 0, &tag);
    func_00130E20(0, 0);
    tokens = update_render_state_token_pair(2, 0x30000);
    queue_zbuf_register_update(2, 1);
    enqueue_dma_transfer(0, 1, 1, 0, 0, address & 0xFFFFFFF, 6, 0);
    func_002D7DD0(&color, 0.0f, 0.0f);
    update_render_state_token_pair(2, tokens);
    queue_zbuf_register_update(2, 0);
    func_00134600(0, 0);
}

s32 func_002A7470(void)
{
    s32 i;
    s32 step;
    Sequencer *sequencer = D_0042847C;

    if (sequencer == 0)
        return 0;
    step = sequencer->step;
    if (sequencer->is_tinted)
        begin_tint();
    for (i = 0; i < sequencer->sprite_count - sequencer->front_count; i++)
        draw_sprite(sequencer, step, i);
    if (sequencer->is_tinted) {
        func_00131DF0();
        end_tint();
    }
    if (sequencer->track_count > 0) {
        set_render_runtime_word_00231E00(D_0042847C->word);
        push_render_state_record(0);
        for (i = 0; i < sequencer->track_count; i++) {
            func_002A5730(&sequencer->tracks[step][i], sequencer->frame_time);
            if (sequencer->selected != -1 && sequencer->selected == i)
                func_002A5830(&sequencer->tracks[step][i], &sequencer->channels[i]);
            else
                func_002A59F0(&sequencer->tracks[step][i], &sequencer->channels[i]);
        }
        pop_render_state_record();
        flush_render_queue_records();
    }
    if (sequencer->sprite_count > 0) {
        for (i = sequencer->sprite_count - sequencer->front_count; i < sequencer->sprite_count; i++)
            draw_sprite(sequencer, step, i);
    }
    func_002A5B10(sequencer);
    return func_002A5480();
}
