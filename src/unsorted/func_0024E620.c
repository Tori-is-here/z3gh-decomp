#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
extern s8 D_00428074;
typedef struct Table { u8 unknown_00[0x80]; s16 flags; } Table;
extern Table *D_00427A64;
extern void func_00256A20();
extern void func_001EAB80(void *);
extern void set_character_render_scalar_disabled(void *);
extern void set_record_word_0x38_to_minus_one(void *);
extern void func_0020B650(void *);
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Hit { Vector position, previous; f32 size; s32 unknown_24; void (*callback)(); void *work; s16 kind; s16 unknown_32; s8 target; s8 owner; s16 number; u32 flags; u32 unknown_3C; } Hit;
typedef struct Actor { u8 unknown_00[0x38]; s32 life; } Actor;
typedef struct Work { f32 time; s16 flags; s16 number; u8 *character; u8 *setup; Vector previous, position, velocity; s32 unknown_40; Actor *actor; s32 unknown_48; f32 size; } Work;
static inline s32 is_frozen(void)
{
    if (g_render_data_base)
        return *(s8 *)(g_render_data_base + 0x8AF2) != 0 && *(f32 *)(g_render_data_base + 0x895C) > 0.0f;
    return 0;
}
static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}
s32 func_0024E620(Work *work)
{
    s16 flags = work->flags;
    u8 *setup = work->setup;
    u8 *character = work->character;
    if (flags & 0x8000)
        return 1;
    if (D_00427A64->flags & 0x100)
        return 1;
    if (is_frozen())
        return 0;
    if (!(flags & 0x4000) && (work->time <= 12.0f || (flags & 0x2000))) {
        set_character_render_scalar_disabled(character);
        if (work->actor) {
            set_record_word_0x38_to_minus_one(work->actor);
            work->actor = 0;
        }
        work->time = 12.0f;
        work->flags |= 0x4000;
    }
    work->time -= frame_step();
    if (work->time < 0.0f) {
        work->time = 0.0f;
        work->flags |= 0x8000;
        work->flags &= ~0x800;
    }
    if (work->flags & 0x800) {
        Hit hit;
        vu_copy(&hit.position, &work->position);
        vu_copy(&hit.previous, &work->previous);
        hit.size = work->size;
        hit.callback = func_00256A20;
        hit.work = work;
        hit.kind = 2;
        hit.unknown_32 = 0;
        hit.number = work->number;
        hit.target = *(s32 *)(*(u8 **)(character + 0x1354) + 0x1350);
        hit.owner = *(s32 *)(character + 0x1350);
        hit.flags = (work->flags & 0x400) != 0;
        hit.flags |= 8;
        func_001EAB80(&hit);
        work->flags &= ~0x400;
    }
    vu_add(&work->position, &work->position, &work->velocity);
    work->size += *(f32 *)(setup + 0xD0) * frame_step();
    if (work->actor) {
        func_0020B650(work->actor);
        if (work->actor->life < 0)
            work->actor = 0;
    }
    return 0;
}
