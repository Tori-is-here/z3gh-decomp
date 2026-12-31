#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 x; f32 y; f32 z; f32 w; } Vector;
typedef struct Shape { Vector position; Vector scale; Vector rotation; Vector color; Vector second_color; } Shape;
typedef struct Timer { f32 time; s32 unknown_04; f32 length; f32 start; s32 mode; } Timer;
typedef struct Sprite {
    s32 number; Timer timer; u8 unknown_18[8]; Vector center; s32 blend; u8 unknown_34[0xC]; Shape from; Shape to;
} Sprite;
typedef struct Image { s32 number; u8 unknown_04[0xC]; Vector center; s32 blend; u8 unknown_24[0xC]; Shape shape; } Image;
typedef struct Pack { u8 unknown_00[0x10]; s32 count; s32 unknown_14; s32 first; } Pack;
typedef struct Textures { Pack *pack; s32 flags; } Textures;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(void *, s32);
extern void update_render_state_words(s32, s32, s32, s32, s32);
extern s64 update_render_value_pair_a(s32, s64);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void func_0012FD00(void);
extern void func_002A5EB0(Image *);
static inline void vu_blend(void *out, void *first, void *second, f32 rate)
{
    u32 bits;

    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, rate
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz acc, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}

static inline f32 blend(f32 first, f32 second, f32 rate)
{
    return first * (1.0f - rate) + second * rate;
}
static inline void copy_shape(Shape *out, Shape *shape)
{
    vu_copy(&out->position, &shape->position);
    vu_copy(&out->scale, &shape->scale);
    vu_copy(&out->rotation, &shape->rotation);
    vu_copy(&out->color, &shape->color);
    vu_copy(&out->second_color, &shape->second_color);
}
static inline f32 get_rate(Timer *timer)
{
    if (!(timer->length < 0.0f))
        return (timer->start - timer->time) / timer->length;
    return 0.0f;
}
static inline void mix_shape(Shape *out, Shape *from, Shape *to, f32 rate)
{
    vu_blend(&out->position, &from->position, &to->position, rate);
    vu_blend(&out->scale, &from->scale, &to->scale, rate);
    vu_blend(&out->rotation, &from->rotation, &to->rotation, rate);
    vu_blend(&out->color, &from->color, &to->color, rate);
    out->color.w = from->color.w * (1.0f - rate) + to->color.w * rate;
    vu_blend(&out->second_color, &from->second_color, &to->second_color, rate);
    out->second_color.w = from->second_color.w * (1.0f - rate) + to->second_color.w * rate;
}
void func_002A6070(Sprite *sprite, Textures *textures)
{
    Image image;
    s32 first;
    s32 last;
    Timer *timer = &sprite->timer;

    image.number = sprite->number;
    vu_copy(&image.center, &sprite->center);
    image.blend = sprite->blend;
    first = textures->pack->first;
    last = first + textures->pack->count - 1;
    if (sprite->number < first || sprite->number > last)
        sprite->number = first;
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(textures->pack, textures->flags);
    update_render_state_words(0x800, 0, 0, 0x800, 0);
    update_render_state_words(0x20000000, 0, 0, 0x20000000, 0);
    update_render_value_pair_a(0, image.blend);
    push_vu_register_state(0);
    switch (timer->mode) {
    case 0:
        copy_shape(&image.shape, &sprite->from);
        func_002A5EB0(&image);
        break;
    case 1:
        mix_shape(&image.shape, &sprite->from, &sprite->to, get_rate(timer));
        func_002A5EB0(&image);
        break;
    case 2:
    default:
        copy_shape(&image.shape, &sprite->to);
        func_002A5EB0(&image);
        break;
    }
    update_render_state_words(0, 0x800, 0, 0, 0);
    update_render_state_words(0, 0x20000000, 0, 0, 0);
    pop_vu_register_states(1);
    func_0012FD00();
}
