#include "m2c_prelude.h"

typedef struct Animation {
    void *channel;
    u8 unknown_04[0x1C];
    void *output;
    s32 unknown_24;
    f32 time;
    s32 length;
    u32 flags;
    f32 speed;
} Animation;

extern void dispatch_transform_channel_sample(void *, void *, s32, f32);
extern s32 is_render_feature_bit_0_set(void);
extern f32 get_render_scalar_value(void);

static inline void advance(Animation *animation)
{
    if (animation->flags & 2)
        return;
    animation->time += animation->speed * get_render_scalar_value();
    if (animation->time >= animation->length) {
        if (animation->flags & 1)
            animation->time -= animation->length - 1;
        else
            animation->time = animation->length - 1;
    }
}

/* Samples an animation and moves its time on. At the end it starts again or stays on the last
 * frame. */
void func_0023ADC0(Animation *animation)
{
    if (!(animation->flags & 2))
        dispatch_transform_channel_sample(animation->channel, animation->output, animation->unknown_24,
                                          animation->time);
    if (is_render_feature_bit_0_set())
        return;
    advance(animation);
}
