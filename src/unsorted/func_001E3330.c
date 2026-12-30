#include "m2c_prelude.h"

#define F(o) (*(f32 *)(character + (o)))
#define W(o) (*(s32 *)(character + (o)))
typedef struct Step { s16 action; s16 unknown_02, unknown_04; s8 kind; u8 unknown_07[2]; s8 cost; u8 unknown_0A[10]; } Step;
typedef struct Sequence { u8 unknown_00[0xD4]; Step steps[8]; } Sequence;
typedef struct Sound { u8 unknown_00[0x20]; s32 side; u8 unknown_24[4]; s16 number; u8 unknown_2A[22]; } Sound;
extern void request_character_render_slot_resource(u8 *, s32);
extern void refresh_character_slot_resource_state(u8 *, s32);
extern void select_character_animation_variant(u8 *, s32);
extern s32 count_character_animation_selector_matches(void *, s32);
extern void func_0022AA80(s32, s32 *);
extern void func_002481B0(s32, Sound *);
extern void func_001D6800(u8 *);
extern u8 *func_0021EC70(s32);
extern void func_001EA470(s32, s32, u32, s32 *, f32, f32);
extern void func_0024B520(u8 *);
static inline void notify_cost(u8 *character, s32 *event)
{
    f32 cost;
    event[0] = W(0x1350);
    event[1] = 1;
    if (**(s16 **)(character + 0xBB0) != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        cost = 0.0f;
    else
        cost = (*(Sequence **)(character + 0x1CF8))->steps[W(0xBA4)].cost * 1000;
    event[2] = cost;
    func_0022AA80(8, event);
}
static inline void reduce_timer(u8 *character, f32 amount)
{
    u8 *side;
    F(0x1A54) = F(0x1A50);
    F(0x1A50) -= amount;
    F(0x1A50) = F(0x1A50) > 0.0f ? F(0x1A50) : 0.0f;
    side = func_0021EC70(W(0x1350));
    *(f32 *)(side + 0xF4) = F(0x1A50);
    if ((s32)F(0x1A54) / 60 > (s32)F(0x1A50) / 60)
        func_001EA470(W(0x1350) + 2, 0x34, 0, 0, 0.0f, 1.0f);
}
static inline void start_timer(u8 *character, s32 *event)
{
    W(0x1A4C) = 1;
    F(0x1A50) = 600.0f;
    event[0] = W(0x1350);
    event[1] = 1;
    func_0022AA80(0x33, event);
}
void func_001E3330(u8 *character)
{
    s32 event[4];
    s32 cost[4];
    Sound sound;
    if (W(0x1CFC) != 0x2A)
        return;
    request_character_render_slot_resource(character, 1);
    refresh_character_slot_resource_state(character, 1);
    if (W(0x1DBC) != 0) {
        select_character_animation_variant(character + 0x650, 1);
        notify_cost(character, cost);
        sound.side = W(0x1350);
        sound.number = W(0xBA4);
        func_002481B0(1, &sound);
    }
    start_timer(character, event);
    func_001D6800(character);
    reduce_timer(character, 0.0f);
    func_0024B520(character);
}
