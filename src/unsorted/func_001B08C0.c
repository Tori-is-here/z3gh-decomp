#include "m2c_prelude.h"
#include "vu_inline.h"

/* Advances the clock of the character presentation. Every 180 frames the camera
 * request for the next character starts; the last one ends the presentation. */

typedef struct Character {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0x1300];
    s32 slot;
    u8 unknown_1354[0x450];
    s32 heading;
    u8 unknown_17A8[0x314];
    s16 pose;
} Character;

typedef struct Render {
    u8 unknown_0000[0x8918];
    s32 count;
    u8 unknown_891C[0x14];
    f32 step;
    u8 unknown_8934[0x18];
    f32 time;
    f32 previous;
    u8 unknown_8954[12];
    f32 fade;
    f32 fade_step;
    u8 unknown_8968[12];
    Character *characters[2];
} Render;

typedef struct Request {
    u8 unknown_00[0x10];
    f32 position[4];
    s32 is_active;
    s32 kind;
    s32 slot;
    s32 unknown_2C;
    s32 unknown_30;
    u32 model;
    s32 pose;
    s32 unknown_3C;
    u8 unknown_40[4];
    f32 unknown_44;
    u8 unknown_48[4];
    f32 angle;
} Request;

extern u8 *g_render_data_base;
#define RENDER ((Render *)g_render_data_base)

extern void (*D_0041F95C[])(void);

extern void dispatch_character_operation_callback(s32, void *);
extern u32 get_character_slot_word_0x270c(s32);
extern void func_001AA3A0(s32, void *);
extern s32 func_001ADEE0(void);
extern void *memset(void *, s32, u32);

static inline void start_pose_request(Character *character)
{
    Request request;

    memset(&request, 0, sizeof(request));
    request.model = get_character_slot_word_0x270c(character->slot);
    request.pose = character->pose;
    request.is_active = 1;
    request.kind = 7;
    request.unknown_30 = 8;
    request.unknown_3C = 0;
    request.unknown_44 = 0.5f;
    request.angle = 360.0f * (character->heading / 65536.0f);
    vu_copy(request.position, character->position);
    func_001AA3A0(1, &request);
}

static inline void start_slot_request(Character *character)
{
    Request request;

    memset(&request, 0, sizeof(request));
    request.kind = 0;
    request.is_active = 1;
    request.slot = character->slot;
    func_001AA3A0(1, &request);
}

void func_001B08C0(void)
{
    Render *render = RENDER;
    f32 *before = &render->previous;
    f32 *now = &render->time;
    s32 turn = *now / 180.0f;
    s32 previous = *before / 180.0f;

    if (turn != previous) {
        Character *character = render->characters[turn];

        dispatch_character_operation_callback(1, character);
        if (character->pose >= 0)
            start_pose_request(character);
        else
            start_slot_request(character);
    }

    RENDER->previous = RENDER->time;
    RENDER->time += RENDER->step;
    if (RENDER->time > 1.0e8f) {
        RENDER->previous = 0.0f;
        RENDER->time = RENDER->step;
    }

    if (func_001ADEE0() || render->time >= render->count * 180.0f) {
        D_0041F95C[0]();
        render = RENDER;
        render->fade = 1.0f;
        render->fade_step = 0.025f;
    }
}
