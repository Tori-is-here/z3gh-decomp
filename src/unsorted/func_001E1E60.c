#include "m2c_prelude.h"
typedef struct Character Character;

struct Character {
    u8 unknown_0000[0x1350];
    s32 side;
    u8 unknown_1354[4];
    Character *partner;
    u8 unknown_135C[0x478];
    f32 energy;
    f32 energy_base;
    u8 unknown_17DC[8];
    f32 energy_reserve;
    u8 unknown_17E8[0x258];
    f32 boost_time;
    u8 unknown_1A44[0x70];
    void *aura;
    u8 unknown_1AB8[0x558];
    s8 uses_reserve;
    u8 unknown_2011[4];
    s8 is_partner;
};

typedef struct Aura {
    Character *owner;
    s32 active;
    s32 unknown_08;
    u8 color[4];
    u8 color2[4];
    f32 alpha;
} Aura;

typedef struct Task {
    u8 unknown_00[0x30];
    Aura aura;
} Task;

typedef struct Event {
    s32 side;
    s32 value;
    s32 unknown_08[2];
} Event;

typedef struct Request {
    u8 unknown_00[0x20];
    s32 side;
    s32 value;
    u8 unknown_28[0x18];
} Request;

extern u8 *g_render_data_base;
extern const char D_00420BB0[];
extern void func_0022AA80(s32, Event *);
extern void func_002481B0(s32, Request *);
extern Task *register_tcb(void *, s32, s32, s32, s32, const char *);
extern void record_character_animation_status_event(s32, Character *);
extern void func_001D8130();

typedef struct Counter {
    u8 unknown_0000[0x89E6];
    s16 count;
} Counter;

static inline s32 get_side(Character *character)
{
    return character->is_partner != 0 ? character->partner->side : character->side;
}

static inline void create_aura(Character *character, s32 active)
{
    Task *task = register_tcb(func_001D8130, 0, 0x5390, 32, 0x40002000, D_00420BB0);
    character->aura = task;
    task->aura.owner = character;
    task->aura.active = active ? 1 : 0;
    task->aura.unknown_08 = 0;
    task->aura.alpha = 0.64f;
    task->aura.color[0] = 200;
    task->aura.color[1] = 50;
    task->aura.color[2] = 20;
    task->aura.color2[0] = 200;
    task->aura.color2[1] = 100;
    task->aura.color2[2] = 100;
}

void func_001E1E60(Character *character, s32 active)
{
    Request request;
    Event event;

    if (character->uses_reserve == 0) {
        character->uses_reserve = 1;
        event.side = character->side;
        event.value = 1;
        func_0022AA80(53, &event);
        character->energy_reserve = character->boost_time > 0.0f ? character->energy_base : character->energy;
        if (character->aura == 0)
            create_aura(character, active);
        if (active == 0) {
            request.side = character->side;
            request.value = 1;
            func_002481B0(2, &request);
        }
        {
            u8 *scene = g_render_data_base;
            s32 side = get_side(character);
            ((Counter *)(scene + side * 0x48))->count++;
        }
        record_character_animation_status_event(6, character);
    }
}
