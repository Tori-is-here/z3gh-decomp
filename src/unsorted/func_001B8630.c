#include "m2c_prelude.h"
#include "vu_inline.h"
extern void advance_character_frame_state_with_unit_scale(void *, s32);
extern void set_character_render_scalar_disabled(void *);
extern void record_character_animation_status_event(s32, void *);
extern void dispatch_character_action_callback(s32, s32);
extern void add_character_status_property_value(void *, s32, s32);
extern u32 advance_pseudorandom_state(s32);
extern void (*D_0041FAD0[])(void *);
static inline void vu_interpolate(void *out, void *first, void *second, f32 rate)
{
    f32 value = rate;
    u32 bits;
    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, value
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(out)
    }
}
#define S8(o) (*(s8 *)(character + (o)))
#define S16(o) (*(s16 *)(character + (o)))
#define F32(o) (*(f32 *)(character + (o)))
#define OPPONENT (*(u8 **)(character + 0x1354))
static inline void start_action(u8 *character, s32 action)
{
    S8(0x2004) = 1;
    S8(0x1FFB) = 1;
    S16(0xCB6) = 0;
    S8(0x2006) = 0;
    D_0041FAD0[action](character);
    record_character_animation_status_event(1, character);
}
void func_001B8630(u8 *character)
{
    advance_character_frame_state_with_unit_scale(character, 0);
    switch (S16(0xCB4)) {
    case 0: {
        f32 rate = F32(0xCB8) / 60.0f;
        rate = rate < 1.0f ? rate : 1.0f;
        vu_interpolate(character + 0x40, character + 0x40, character + 0x100, rate * rate);
        if (F32(0xCB8) > 60.0f)
            S16(0xCB4) = 1;
        break;
    }
    case 1:
        vu_copy(character + 0x40, character + 0x100);
        if (*(s16 *)(OPPONENT + 0xCAC) != 0x1D) {
            set_character_render_scalar_disabled(character);
            S16(0xCB4) = 3;
        }
        break;
    case 2:
        if (*(s16 *)(OPPONENT + 0xCAC) != 0x1D && *(s16 *)(OPPONENT + 0xCAC) != 0x1E) {
            set_character_render_scalar_disabled(character);
            S16(0xCB4) = 3;
        }
        S16(0x1A34)++;
        if (S16(0x1A34) % 8 == 7) {
            if (S16(0x1A34) < 300) {
                S16(0x1A38) = S16(0x1A38) + S16(0x1A36);
                S16(0x1A36) = 0;
            } else if (S16(0x1A38) > *(s16 *)(OPPONENT + 0x1A38)) {
                S16(0x1A38) += 10;
            } else if (S16(0x1A38) < *(s16 *)(OPPONENT + 0x1A38)) {
                start_action(character, 30);
            } else {
                s16 extra = advance_pseudorandom_state(0x20) / 10 & 1;
                S16(0x1A38) += extra;
            }
        }
        break;
    case 3:
        if (*(s32 *)(character + 0xC64)) {
            S16(0xCB4) = 1;
            start_action(character, 0);
            dispatch_character_action_callback(3, 0);
            add_character_status_property_value(character, 13, 1);
        }
        break;
    }
}
