#include "m2c_prelude.h"

#define F(o) (*(f32 *)(character + (o)))
#define B(o) (*(s8 *)(character + (o)))
extern void set_character_animation_state_mode(u8 *, s32);
static inline void add_value(u8 *character, f32 delta)
{
    F(0x17E8) += delta;
    F(0x17E8) = F(0x17E8) > 1000.0f ? 1000.0f : F(0x17E8) < 0.0f ? 0.0f : F(0x17E8);
    if (F(0x17E8) <= 300.0f)
        *(s32 *)(character + 0x17F0) = 0;
    else if (F(0x17E8) <= 600.0f)
        *(s32 *)(character + 0x17F0) = 1;
    else
        *(s32 *)(character + 0x17F0) = 2;
}
s32 apply_character_animation_value_delta(u8 *character, f32 delta, s32 flags)
{
    if (delta < 0.0f) {
        if (B(0x1FF8) != -1)
            add_value(character, delta);
        return 0;
    }
    add_value(character, delta);
    if (flags & 1) {
        if (!B(0x2010) && !B(0x2013) && F(0x17E8) > 800.0f && (F(0x1A40) > 0.0f ? F(0x17D8) : F(0x17D4)) < 1000.0f)
            set_character_animation_state_mode(character, 1);
    }
    return 0;
}
