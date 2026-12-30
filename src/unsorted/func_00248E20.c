#include "m2c_prelude.h"

extern u8 *g_render_data_base;
extern u8 *D_00427A5C;
extern s8 D_00428074;
typedef struct Message {
    u8 unknown_00[0x50];
    s16 flags;
    s16 operation;
    s16 unknown_54;
    s16 unknown_56;
    s16 unknown_58;
    s16 unknown_5A[9];
    u8 *character;
    u8 unknown_70[8];
    s32 unknown_78;
    u8 unknown_7C[0x18];
    s16 unknown_94;
    s16 unknown_96;
    s16 unknown_98;
    s16 unknown_9A[3];
    s16 unknown_A0;
    s16 unknown_A2;
    s16 unknown_A4;
    s16 unknown_A6[5];
} Message;
extern s32 func_001B2D20(void);
extern void *memset(void *, s32, u32);
extern void prepare_shot_resource_message(void *);
extern void dispatch_character_shot_resource_operation(s32, void *);
static inline f32 frame_step(void)
{
    if (g_render_data_base)
        return *(f32 *)(g_render_data_base + 0x8930);
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

static inline s32 is_paused(void)
{
    if (g_render_data_base)
        return *(s8 *)(g_render_data_base + 0x8AF2) && *(f32 *)(g_render_data_base + 0x895C) > 0.0f;
    return 0;
}

static inline s32 is_stopped(void)
{
    if (g_render_data_base)
        return *(s32 *)(g_render_data_base + 0x892C);
    return 0;
}

static inline s32 is_busy(void)
{
    if (g_render_data_base)
        return *(s16 *)(g_render_data_base + 0x8984);
    return 0;
}

static inline s32 is_running(void)
{
    s32 paused = is_paused();
    u32 stopped = is_stopped();
    return !((stopped | paused) != 0);
}

typedef struct Side {
    u8 unknown_00[0x3C];
    s32 time;
} Side;
void func_00248E20(s32 number)
{
    u8 *character = number * 0x2030 + g_render_data_base + 0x830;
    Side *side = (Side *)(number * 0x480 + D_00427A5C + 0x10);
    if (func_001B2D20() == 4 && is_running() && !is_busy()) {
        side->time += frame_step();
        if (!((s32)side->time < frame_step() * 30.0f)) {
            Message message;
            memset(&message, 0, sizeof(message));
            message.flags = 0x400;
            message.operation = 2;
            message.unknown_54 = 1;
            message.unknown_94 = 1;
            message.unknown_A2 = 3;
            message.character = character;
            message.unknown_98 = 1;
            message.unknown_78 = 0x12;
            message.unknown_A0 = 2;
            message.unknown_56 = 0;
            message.unknown_58 = 0;
            message.unknown_A4 = 3;
            message.unknown_96 = 0;
            prepare_shot_resource_message(&message);
            dispatch_character_shot_resource_operation(message.operation, &message);
            side->time = 0;
        }
    }
}
