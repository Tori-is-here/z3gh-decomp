#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Character {
    u8 unknown_0000[0x650];
    f32 center[4];
    u8 unknown_0660[0x20];
    f32 unknown_0680[4];
    u8 unknown_0690[0x20];
    f32 unknown_06B0[4];
    f32 unknown_06C0[4];
    u8 unknown_06D0[0x20];
    f32 unknown_06F0[4];
    f32 unknown_0700[4];
    u8 unknown_0710[0xC44];
    struct Character *opponent;
    u8 unknown_1358[0xCD8];
} Character;

typedef struct Effect {
    f32 *position;
    f32 *direction;
    u8 unknown_08[4];
    s32 state;
    s32 character;
    u8 unknown_14[0xC];
    s16 kind;
    s16 unknown_22;
    s16 unknown_24;
} Effect;

typedef struct Event {
    f32 position[4];
    f32 direction[4];
    s32 character;
    u8 unknown_24[8];
    s32 duration;
    u8 unknown_30[0x10];
} Event;

typedef struct Scene {
    u8 unknown_000[0x830];
    Character characters[1];
} Scene;

typedef void (*EffectFunction)(Effect *);
extern Scene *g_render_data_base;
extern f32 D_004048E0[4];
extern EffectFunction D_004212F4[];
extern void func_00217620(s16, s16);
extern f32 normalize_vector3_in_place(f32 *);
extern void *memset(void *, s32, u32);
extern void func_002481B0(s32, Event *);

void func_00219320(Effect *effect)
{
    s32 index = effect->character;
    Scene *scene = g_render_data_base;
    Character *character = &scene->characters[index];
    f32 direction[4];
    EffectFunction draw;

    switch (effect->state) {
    case 0: {
        Event event;

        func_00217620(-1, 0x400);
        vu_copy(D_004048E0, character->center);
        vu_subtract(direction, character->opponent->center, D_004048E0);
        normalize_vector3_in_place(direction);
        effect->direction = direction;
        memset(&event, 0, sizeof(Event));
        event.duration = 0x400;
        vu_copy(event.position, character->center);
        vu_copy(event.direction, effect->direction);
        event.character = index;
        func_002481B0(9, &event);
        break;
    }
    case 1:
        vu_subtract(direction, character->center, D_004048E0);
        normalize_vector3_in_place(direction);
        effect->direction = direction;
        break;
    }
    effect->kind = 20;
    effect->unknown_22 = 0;
    effect->unknown_24 = 0;
    effect->position = character->center;
    draw = D_004212F4[0];
    draw(effect);
    effect->position = character->unknown_06F0;
    draw(effect);
    effect->position = character->unknown_0700;
    draw(effect);
    effect->position = character->unknown_06B0;
    draw(effect);
    effect->position = character->unknown_06C0;
    draw(effect);
    effect->position = character->unknown_0680;
    draw(effect);
}
