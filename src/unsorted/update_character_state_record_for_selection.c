#include "m2c_prelude.h"
extern u8 *g_render_data_base;
extern void reset_character_meta_control_state(s32);
extern void apply_character_animation_mode_three_adjustment(void *);
extern void func_001D5810(void);
extern void dispatch_character_state_action(void *, s32);
extern void dispatch_character_operation_callback(s32, void *);
extern u32 advance_pseudorandom_state(s32);
extern u8 D_0058664C[];
typedef struct Pad { u16 held; u8 unknown_02[0xB6]; } Pad;
typedef struct Message { s32 sides; s32 unknown_04; s16 values[4]; } Message;
typedef struct Pair { s8 partner; u8 own, other; s8 first, second; } Pair;
typedef struct Setup { u8 unknown_00[0x94]; Pair pairs[12]; } Setup;
#define S8(o) (*(s8 *)(character + (o)))
#define S16(o) (*(s16 *)(character + (o)))
#define S32(o) (*(s32 *)(character + (o)))
#define F32(o) (*(f32 *)(character + (o)))
#define P(o) (*(u8 **)(character + (o)))
static inline void find_pair(u8 *character, u8 *partner, s32 *result)
{
    s32 i;
    func_001D5810();
    S16(0x1ABA) = -1;
    S16(0x1ABC) = -1;
    if (*(s32 *)(P(0xB80) + 0x50) != 0x69) {
        for (i = 0; i < 12; i++) {
            Pair *pair = &((Setup *)P(0x1CF8))->pairs[i];
            if (pair->partner == -1)
                break;
            if (pair->partner == *(s32 *)(partner + 0x1CFC) && (pair->other & (1 << S32(0xBA4))) && (pair->own & (1 << *(s32 *)(partner + 0xBA4)))) {
                S16(0x1ABA) = pair->first;
                S16(0x1ABC) = pair->second;
                *result = pair->first;
                break;
            }
        }
    }
}
void update_character_state_record_for_selection(u8 *character)
{
    s32 selection = -1;
    u8 *render = g_render_data_base;
    Message message;
    s32 side;
    message.sides = 1 << S32(0x1350);
    reset_character_meta_control_state(0);
    apply_character_animation_mode_three_adjustment(character);
    side = *(s32 *)(render + 0x8940);
    if (side < 0) {
        if (S8(0x1FF8) > -1) {
            message.values[S32(0x1350)] = 0;
            dispatch_character_operation_callback(0, &message);
        }
        S16(0x1AB8) = S32(0xBA4) + 0x2C8;
        return;
    }
    {
        if (side == S32(0x1350)) {
            u8 *partner = P(0x1354);
            S8(0xCBD) = 0;
            find_pair(character, partner, &selection);
            if (selection < 0) {
                s32 pad;
                selection = advance_pseudorandom_state(0x20) / 10 & 1;
                pad = S16(0x13A4);
                if (pad > -1) {
                    u16 held = ((Pad *)D_0058664C)[pad].held;
                    if (held & 0x4000)
                        selection = 1;
                    else if (held & 0x1000)
                        selection = 0;
                }
                selection += S32(0xBA4) * 2;
            }
            S32(0xB70) = selection + 0x2A0;
            S16(0xCB6) = 2;
            S16(0xCB4) = 1;
            dispatch_character_state_action(character, 15);
            dispatch_character_state_action(P(0x1354), 0);
            message.values[S32(0x1350)] = 0;
            dispatch_character_operation_callback(0, &message);
        } else {
            S8(0xCBD) = 0;
            func_001D5810();
            {
                s32 number = S32(0xBA4);
                S16(0xCB6) = 2;
                S16(0xCB4) = 1;
                S32(0xB70) = number + 0x2C0;
            }
            dispatch_character_state_action(character, 15);
            dispatch_character_state_action(P(0x1354), 0);
            if (*(s32 *)(P(0xB74) + 0x10) & 3) {
                S16(0xCB6) = 0;
                message.values[S32(0x1350)] = selection;
            } else {
                message.values[S32(0x1350)] = 0;
            }
            dispatch_character_operation_callback(0, &message);
        }
        F32(0x19FC) = 0.0f;
        F32(0x19F4) = 0.5f;
        F32(0x19F8) = 0.5f;
        F32(0xCA4) = 1.0f;
        F32(0x1A00) = 0.0f;
        F32(0x1A04) = 0.0f;
        F32(0x18C0) = 0.0f;
        F32(0xCA8) = 0.0f;
    }
}
