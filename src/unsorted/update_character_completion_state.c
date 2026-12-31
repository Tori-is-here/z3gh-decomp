#include "m2c_prelude.h"
typedef struct Motion { u8 unknown_00[0x1E]; s16 length; } Motion;
typedef struct Character Character;
struct Character {
    u8 unknown_0000[0x650];
    u8 meta_control[0x554];
    void *current_control;
    void *next_control;
    u8 unknown_0BAC[0x7A4];
    s32 side;
    Character *partner;
    u8 unknown_1358[0x468];
    f32 health;
    u8 unknown_17C4[0x20];
    f32 unknown_17E4;
    u8 unknown_17E8[0xB0];
    s32 frame;
    s32 state;
    u8 unknown_18A0[0x1A8];
    s32 unknown_1A48;
    u8 unknown_1A4C[0x74];
    s32 previous_mode;
    s32 reason;
    u8 unknown_1AC8[0x22C];
    Motion *motion;
    u8 unknown_1CF8[0x1F0];
    s32 mode;
    u8 unknown_1EEC[0xED];
    s8 unknown_1FD9;
    s8 unknown_1FDA;
    u8 unknown_1FDB[9];
    s8 finished;
    u8 unknown_1FE5[0xB];
    s16 unknown_1FF0;
    u8 unknown_1FF2[6];
    s8 locked;
    u8 unknown_1FF9[0x16];
    s8 control_phase;
    s8 unknown_2010;
};
typedef struct Render {
    u8 unknown_0000[0x8984];
    s16 demo;
    u8 unknown_8986[0x167];
    s8 round_over;
    u8 unknown_8AEE[3];
    s8 winner;
} Render;
typedef struct SideEvent { s32 side; s32 value; u8 unknown_08[8]; } SideEvent;
typedef struct SoundRequest { u8 unknown_00[0x20]; s32 side; s32 kind; u8 unknown_28[0x18]; } SoundRequest;
extern Render *g_render_data_base;
extern void *func_001E2690(Character *);
extern void register_character_meta_control_transition(void *, void *);
extern void func_0022AA80(s32, SideEvent *);
extern void func_002481B0(s32, SoundRequest *);
extern void set_character_animation_state_mode(Character *, s32);
static inline s32 magnitude(s32 value)
{
    return value < 0 ? -value : value;
}
static inline void replace_control(Character *character, Render *render)
{
    void *control;

    if (render->demo != 0 && character->locked != -1)
        return;
    control = func_001E2690(character);
    if (character->current_control != control && character->next_control != control) {
        if (character->control_phase == 2) {
            character->control_phase = 0;
            character->unknown_1A48 = -1;
        }
        register_character_meta_control_transition(character->meta_control, control);
    }
}
static inline s32 is_loser(Character *character, Render *render)
{
    s32 loser = 2 - magnitude(render->winner);

    return loser == character->side;
}
s32 update_character_completion_state(Character *character)
{
    Render *render = g_render_data_base;
    SideEvent other;
    SoundRequest request;
    SideEvent event;


    if (character->locked != -1) {
        character->state = -1;
        return -1;
    }
    if (character->state >= 0)
        return character->state;
    replace_control(character, render);
    character->unknown_2010 = 0;
    event.side = character->side;
    event.value = character->unknown_2010;
    func_0022AA80(0x35, &event);
    character->unknown_17E4 = -1.0f;
    request.side = character->side;
    request.kind = 2;
    func_002481B0(2, &request);
    character->state = 0;
    if (render->winner != 0 && is_loser(character, render)) {
        character->reason = 0;
        return character->state;
    }
    if (character->finished == 0) {
        if (character->health > 0.0f && character->unknown_1FDA > 0) {
            character->reason = 0x20;
            character->previous_mode = character->mode;
            character->finished = 1;
            character->state = 2;
            set_character_animation_state_mode(character, 1);
        }
        if (character->unknown_1FD9 > 0) {
            character->reason = 0x1F;
            character->previous_mode = character->mode;
            character->finished = 1;
            character->state = 2;
            render->round_over = 1;
        }
    }
    character->frame++;
    if (character->motion->length < 0 || character->motion->length > character->frame) {
        character->reason = 0x1E;
        character->previous_mode = character->mode;
        character->state = 2;
    }
    if (character->state == 2) {
        if (update_character_completion_state(character->partner) == 0) {
            character->previous_mode = 0;
            character->state = 1;
            character->reason = 0;
        }
    }
    if (character->finished == 0) {
        character->unknown_1FF0 = 0;
        other.side = character->side;
        other.value = 0;
        func_0022AA80(0x32, &other);
    }
    return character->state;
}
