#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Character Character;

struct Character {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0x1300];
    s32 slot;
    Character *opponent;
    Character *partner;
    u8 unknown_135C[0x448];
    s32 angle;
    u8 unknown_17A8[0x314];
    s16 motion;
    u8 unknown_1ABE[0x557];
    s8 is_replaced;
    u8 unknown_2016[0x1A];
};

typedef struct Work {
    u8 unknown_0000[0x7E2];
    s16 mode;
    u8 unknown_07E4[0x4C];
    Character characters[4];
    u8 unknown_88F0[0x48];
    s32 state;
    s32 unknown_893C;
    s32 winner;
    s32 finisher;
    s32 unknown_8948;
    s32 frame;
    s32 step;
    u8 unknown_8954[0x20];
    Character *subject;
    Character *other;
    u8 unknown_897C[0x172];
    s8 is_draw;
} Work;

typedef struct Shot {
    f32 offset[4];
    f32 target[4];
    s32 is_active;
    s32 kind;
    s32 is_wide;
    s32 unknown_2C;
    s32 flags;
    u32 resource;
    s32 motion;
    f32 start;
    f32 length;
    f32 blend;
    s32 unknown_48;
    f32 angle;
} Shot;

extern Work *g_render_data_base;
extern s8 D_0046A5CC[];
extern void dispatch_character_operation_callback(s32, void *);
extern void dispatch_character_action_callback(s32, void *);
extern void func_0022AA80(s32, void *);
extern void func_001AA3A0(s32, Shot *);
extern s32 select_character_audio_variant_and_request(s32, s32);
extern u32 get_character_slot_word_0x270c(s32);
extern void *memset(void *, s32, u32);

static inline void show_wide(void)
{
    Shot shot;

    memset(&shot, 0, sizeof(shot));
    shot.is_active = 1;
    shot.kind = 5;
    shot.is_wide = 1;
    shot.target[0] = 0.0f;
    shot.target[1] = 0.0f;
    shot.target[2] = 20.0f;
    shot.target[3] = 1.0f;
    shot.offset[0] = 0.0f;
    shot.offset[1] = 55.0f;
    shot.offset[2] = 45.0f;
    shot.offset[3] = 1.0f;
    shot.length = 800.0f;
    func_001AA3A0(1, &shot);
}

static inline void show_close(void)
{
    Shot shot;

    memset(&shot, 0, sizeof(shot));
    shot.is_active = 1;
    shot.kind = 5;
    shot.is_wide = 0;
    shot.target[0] = 0.0f;
    shot.target[1] = 0.0f;
    shot.target[2] = 55.0f;
    shot.target[3] = 1.0f;
    shot.offset[0] = 0.0f;
    shot.offset[1] = 0.0f;
    shot.offset[2] = 8.0f;
    shot.offset[3] = 1.0f;
    shot.length = 240.0f;
    func_001AA3A0(1, &shot);
}

static inline void show_motion(Character *character)
{
    Shot shot;

    memset(&shot, 0, sizeof(shot));
    shot.resource = get_character_slot_word_0x270c(character->slot);
    shot.motion = character->motion;
    shot.is_active = 1;
    shot.kind = 7;
    shot.flags = 8;
    shot.blend = 0.5f;
    shot.start = 0.0f;
    shot.angle = 360.0f * (character->angle / 65536.0f);
    vu_copy(shot.target, character->position);
    func_001AA3A0(1, &shot);
}

static inline void set_subject(Work *work, Character *character)
{
    work->subject = character;
    work->other = character->opponent;
}

/* Starts the scene that follows the end of a round. */
void func_001AF3F0(void)
{
    Work *work = g_render_data_base;
    s32 event[4];

    work->state = 6;
    work->frame = 0;
    work->step = 0;
    dispatch_character_operation_callback(3, NULL);
    dispatch_character_action_callback(7, NULL);
    event[0] = 0;
    func_0022AA80(0x28, event);
    func_0022AA80(0x29, event);
    func_0022AA80(0x2B, event);
    switch (work->mode) {
    case 0: {
        Character *character;

        work->is_draw = 0;
        func_0022AA80(0x1E, NULL);
        character = &work->characters[0];
        if (character->is_replaced)
            character = character->partner;
        work->subject = character->opponent;
        work->other = character;
        show_wide();
        select_character_audio_variant_and_request(8, -1);
        break;
    }
    case 1:
        if (work->winner >= 0) {
            Character *character;

            work->is_draw = 0;
            func_0022AA80(work->winner + 0x1C, NULL);
            character = &work->characters[work->winner];
            work->subject = character;
            work->other = character->opponent;
            if (character->motion >= 0)
                show_motion(work->subject);
            else
                show_close();
            select_character_audio_variant_and_request(7, -1);
        } else {
            work->is_draw = 1;
            func_0022AA80(0x1F, NULL);
            select_character_audio_variant_and_request(9, -1);
        }
        break;
    case 2:
    case 5:
        if (work->winner < 0) {
            work->is_draw = 1;
            func_0022AA80(0x1F, NULL);
            select_character_audio_variant_and_request(9, -1);
            break;
        }
        work->is_draw = 0;
        if (work->finisher >= 0 || (work->mode == 5 && D_0046A5CC[0] == 3)) {
            Character *character;

            func_0022AA80(work->winner + 0x1C, NULL);
            character = &work->characters[work->winner];
            work->subject = character;
            work->other = character->opponent;
            if (character->motion >= 0)
                show_motion(work->subject);
            else
                show_close();
            select_character_audio_variant_and_request(7, -1);
        } else {
            func_0022AA80(0x1E, NULL);
            set_subject(work, &work->characters[work->winner]);
            show_wide();
            select_character_audio_variant_and_request(8, -1);
        }
        break;
    }
}
