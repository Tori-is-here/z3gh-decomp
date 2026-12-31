#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0xCB6];
    s16 unknown_0CB6;
    u8 unknown_0CB8[6];
    s8 unknown_0CBE;
    u8 unknown_0CBF[0x11];
    u8 animation[0xB73];
    s8 unknown_1843;
    u8 unknown_1844[0x1C4];
    s32 unknown_1A08;
    u8 unknown_1A0C[0x52];
    s8 unknown_1A5E;
    u8 unknown_1A5F[5];
    s8 unknown_1A64;
    u8 unknown_1A65[0x5F];
    s32 unknown_1AC4;
    u8 unknown_1AC8[0x530];
    s8 unknown_1FF8;
    u8 unknown_1FF9[0xB];
    s8 unknown_2004;
    u8 unknown_2005[0x12];
    s8 unknown_2017;
    u8 unknown_2018[0x18];
} Actor;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x50];
    s32 unknown_896C;
    u8 unknown_8970[0x14];
    s16 unknown_8984;
    u8 unknown_8986[2];
    s16 id;
    u8 unknown_898A[2];
    s16 unknown_898C;
    s16 unknown_898E;
    s16 unknown_8990;
    s16 loser;
    u8 unknown_8994[0x159];
    s8 is_finished;
    s8 unknown_8AEE;
    s8 unknown_8AEF;
    u8 unknown_8AF0;
    s8 unknown_8AF1;
    s8 unknown_8AF2;
    s8 unknown_8AF3;
    u8 unknown_8AF4[4];
    s8 unknown_8AF8;
} RenderData;

typedef struct Motion {
    u8 unknown_00[0x20];
    s32 is_enabled;
    s32 kind;
    u8 unknown_28[8];
    s32 flags;
    u8 unknown_34[0x1C];
} Motion;

extern RenderData *g_render_data_base;
extern void *memset(void *, s32, u32);
extern void func_001AA3A0(s32, Motion *);
extern void func_0021EBF0(s32);
extern void func_001E6420(void *);
extern void release_character_render_context_and_components(Actor *, s32);
extern void reset_character_audio_route_gains(s32);
extern void dispatch_character_light_scene_with_current_vector(s32);
extern void mask_and_set_render_feature_flags(s32, s32);

static inline Actor *get_actor(RenderData *data, s32 number)
{
    number = (s16)number * sizeof(Actor);
    return (Actor *)((u8 *)(number + (s32)data) + 0x830) - 1;
}

static inline void reset_data(RenderData *data, s32 defeated)
{
    data->unknown_8984 = 0;
    data->unknown_898C = 0;
    data->unknown_898E = 0;
    data->loser = 0;
    data->is_finished = 0;
    data->unknown_8AEE = 1;
    data->unknown_8AEF = defeated ? 0 : 1;
    data->unknown_8AF2 = 0;
    data->unknown_8AF3 = -1;
    data->unknown_896C = 0;
    data->unknown_8AF8 = 0;
}

static inline void reset_actor(Actor *actor, s32 defeated)
{
    actor->unknown_0CBE = 0;
    actor->unknown_1A08 = 0;
    actor->unknown_1A5E = -1;
    actor->unknown_1A64 = 0;
    actor->unknown_2004 = defeated ? 0 : 1;
    actor->unknown_2017 = 0;
    func_001E6420(actor->animation);
}

static inline void reset_motion(void)
{
    Motion motion;
    memset(&motion, 0, sizeof(motion));
    motion.flags = 2;
    motion.is_enabled = 0;
    motion.kind = 0;
    func_001AA3A0(1, &motion);
}

/* Clears the state that a finished round leaves on the fighters. */
s32 func_001B27F0(s32 *id)
{
    RenderData *data = g_render_data_base;
    s32 defeated;
    s32 active;
    s32 alive;
    s32 i;
    s32 j;
    Actor *actor;
    if (data == 0)
        return 0;
    if (data->id != *id)
        return 0;
    defeated = 0;
    alive = 0;
    if (data->loser != 0 && get_actor(data, data->loser)->unknown_1FF8 <= -1)
        defeated = 1;
    reset_data(data, defeated);
    active = 0;
    for (i = 0; i < data->count; i++) {
        actor = &data->actors[i];
        if (actor->unknown_1843 >= 0 || actor->unknown_1AC4 > 0) {
            active = 1;
            break;
        }
    }
    for (j = 0; j < data->count; j++) {
        actor = &data->actors[j];
        if (data->actors[j].unknown_1FF8 >= 0) {
            if (!defeated && !data->unknown_8AF1 && !active)
                actor->unknown_1FF8 = 2;
            actor->unknown_0CB6 = 0;
        }
        reset_actor(actor, defeated);
        if (actor->unknown_1AC4 > 0) {
            alive = 1;
            data->is_finished = 1;
        }
        release_character_render_context_and_components(actor, -1);
    }
    reset_character_audio_route_gains(0);
    if (!data->unknown_8AF1) {
        if (!alive || !data->unknown_8990)
            reset_motion();
        if (!alive)
            func_0021EBF0(3);
    }
    data->unknown_8990 = 0;
    dispatch_character_light_scene_with_current_vector(1);
    mask_and_set_render_feature_flags(-5, 0);
    return 0;
}
