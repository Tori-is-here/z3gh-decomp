#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct Track {
    void *source;
    void *a;
    void *b;
    void *c;
    u8 unknown_10[0x10];
    s32 start;
    s32 end;
    s16 unknown_28;
    s16 record;
    s16 flags;
    s16 unknown_2E;
} Track;
typedef struct Setup {
    u8 unknown_00[0x24];
    s32 flags;
    s16 unknown_28;
    s16 record;
    u8 unknown_2C[4];
} Setup;
typedef struct Work {
    u8 unknown_000[0x10];
    f32 origin[4];
    f32 position[4];
    u8 unknown_030[0x174];
    void *track;
    void *sprite;
    u8 unknown_1AC[0x10];
    void *effect;
    u32 flags;
} Work;
typedef struct Scene {
    u8 unknown_00[0x2C];
    s32 flags;
    u8 unknown_30[4];
    s16 kind;
    s16 character;
} Scene;
typedef struct Task {
    u8 unknown_00[0x14];
    s32 state;
    u8 unknown_18[4];
    u8 *owner;
} Task;
extern Work *D_00427D24;
extern Scene *D_00427A54;
extern s32 D_0040F380[];
extern s32 D_0040F4F4[];
extern void *memset(void *, s32, u32);
extern void process_atr_track_records(Track *);
extern void func_002C6DA0(s32);
extern void set_record_word_0x38_to_minus_one(void *);
extern void func_002C5FB0(void **, Setup *);
static inline s32 effect_record(Scene *scene)
{
    if (scene->character == 7 && scene->kind == 4)
        return *D_0040F4F4;
    return D_0040F380[scene->character];
}

void func_002C6540(Task *task)
{
    Scene *scene = D_00427A54;
    u8 *character = *(u8 **)(task->owner + 0xB4);
    u8 *owner = task->owner;
    Vector up = {0.0f, 0.0f, -1.0f, 1.0f};
    Track track;
    Setup setup;
    switch (task->state) {
    case 0:
        D_00427D24->flags |= 2;
        scene->flags &= ~2;
        memset(&track, 0, sizeof(track));
        track.unknown_2E = 0x400;
        track.record = 0xB;
        track.flags |= 0x6000;
        vu_copy(D_00427D24->position, character + 0x11C0);
        vu_clear(D_00427D24->origin);
        track.start = scene->kind * 2 + 0x19;
        track.end = scene->kind * 2 + 0x19;
        track.source = owner + 0x160;
        D_00427D24->track = owner + 0x160;
        track.c = (track.a = (track.b = D_00427D24->origin));
        process_atr_track_records(&track);
        func_002C6DA0(track.record);
        if (D_00427D24->effect) {
            set_record_word_0x38_to_minus_one(D_00427D24->effect);
            D_00427D24->effect = 0;
        }
        memset(&setup, 0, sizeof(setup));
        setup.record = effect_record(D_00427A54) + 0xD;
        setup.flags = 0x400008;
        func_002C5FB0(&D_00427D24->effect, &setup);
        break;

    case 1:
        D_00427D24->flags &= ~2;
        if (D_00427D24->sprite) {
            set_record_word_0x38_to_minus_one(D_00427D24->sprite);
            D_00427D24->sprite = 0;
        }
        break;
    }
}
