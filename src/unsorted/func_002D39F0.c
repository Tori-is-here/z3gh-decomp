#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0x1354];
    struct Actor *opponent;
    u8 unknown_1358[0x4C];
    s16 unknown_13A4;
    u8 unknown_13A6[0xC52];
    s8 unknown_1FF8;
    u8 unknown_1FF9[0xB];
    s8 unknown_2004;
    u8 unknown_2005[0x2B];
} Actor;

typedef struct Render {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x1CC];
    u32 flags;
    u8 unknown_8AEC;
    s8 unknown_8AED;
} Render;

typedef struct Lesson {
    Actor *actor;
    u8 unknown_04[8];
    s32 number;
    u8 unknown_10[0x20];
    s8 unknown_30;
    u8 unknown_31[0xC];
    s8 is_shown;
} Lesson;

extern Render *g_render_data_base;
extern Lesson *D_004284E8;
extern void dispatch_character_state_action(Actor *, s32);
extern void func_0022AA80(s32, void *);
extern void func_002F3ED0(s32);

static inline void set_flag(u32 flag)
{
    Render *render = g_render_data_base;

    if (render != NULL) {
        s16 mask = -1;

        render->flags = render->flags & mask;
        render->flags |= flag;
    }
}

/* Starts a lesson of the tutorial: stops the fighters and sets the flags for what is not allowed yet. */
void func_002D39F0(void)
{
    struct {
        s32 is_enabled;
        u8 unknown_04[12];
    } request;

    Render *render = g_render_data_base;
    Lesson *lesson = D_004284E8;
    Actor *actors;
    s32 i;

    render->unknown_8AED = 0;
    actors = render->actors;
    for (i = 0; i < render->count; i++)
        dispatch_character_state_action(&actors[i], 0);
    lesson->unknown_30 = -1;
    switch (lesson->number) {
    case 17:
    case 19:
    case 21:
    case 33:
        lesson->actor->unknown_13A4 = -2;
        break;
    case 30:
        set_flag(0x100);
        break;
    case 31:
        set_flag(0x200);
        break;
    case 32:
        lesson->actor->opponent->unknown_2004 = 0;
        lesson->actor->opponent->unknown_1FF8 = 0;
        break;
    }
    if (lesson->number < 6) {
        set_flag(1);
        set_flag(2);
    }
    if (lesson->number < 17)
        set_flag(0x1000);
    if (lesson->number < 19)
        set_flag(0x2004);
    if (lesson->number < 21)
        set_flag(8);
    if (lesson->number < 23)
        set_flag(0x40);
    if (lesson->number < 29)
        set_flag(0x80);
    if (lesson->number < 30)
        set_flag(0x200);
    if (lesson->number < 31)
        set_flag(0x100);
    if (lesson->number < 32)
        set_flag(0x800);
    if (lesson->number < 33)
        set_flag(0x400);
    if ((u32)(lesson->number - 21) < 2)
        set_flag(0x20);
    if (lesson->number == 33)
        set_flag(0x3008);
    request.is_enabled = 1;
    func_0022AA80(39, &request);
    lesson->is_shown = 0;
    if (lesson->number >= 6) {
        switch (lesson->number) {
        case 13:
        case 14:
        case 16:
        case 24:
        case 25:
        case 26:
        case 27:
        case 29:
        case 30:
        case 17:
        case 19:
        case 21:
        case 33:
            lesson->is_shown = 0;
            break;
        default:
            lesson->is_shown = 1;
            break;
        }
    }
    if (lesson->is_shown)
        func_002F3ED0(1);
}
