#include "m2c_prelude.h"

typedef struct Effect {
    u8 unknown_00[0x38];
    s32 state;
} Effect;

typedef struct Entry {
    struct Entry *next;
    struct Entry *previous;
    void (*update)(struct Entry *);
    void (*finish)(struct Entry *);
    Effect *effect;
    f32 time;
    f32 limit;
    s16 side;
    s16 flags;
} Entry;

typedef struct Settings {
    u8 unknown_00[0x100];
    s16 is_paused;
} Settings;

extern Settings *D_00427A54;
extern Entry *D_0051E650[];
extern u8 D_0051E6D0[];
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void func_0020EFC0(Entry *);

static inline s32 is_halted(u8 *render)
{
    s32 halted;
    if (render)
        halted = *(s32 *)(render + 0x892C);
    else
        halted = 0;
    return halted;
}

static inline s32 is_running(u8 *render)
{
    if (*(f32 *)(render + 0x895C) <= 0.0f)
        return 0;
    return 1;
}

static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}

static inline s32 is_frozen(u8 *render)
{
    s32 frozen;
    if (render)
        frozen = is_timed(render);
    else
        frozen = 0;
    return frozen;
}

static inline s32 frozen_side(u8 *render)
{
    s32 side;
    if (render)
        side = is_timed(render) ? *(s8 *)(render + 0x8AF3) : -1;
    else
        side = -1;
    return side;
}

static inline s32 is_event(u8 *render)
{
    s32 event;
    if (render)
        event = *(s16 *)(render + 0x8984);
    else
        event = 0;
    return event;
}

static inline s32 is_side_frozen(u8 *render, s32 side)
{
    if (is_frozen(render) && side == frozen_side(render))
        return 1;
    return 0;
}

static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}

static inline void finish_entry(Entry *entry)
{
    entry->update = (void (*)(Entry *))-1;
    if ((s32)entry->finish > 0)
        entry->finish(entry);
}

static inline void check_limit(Entry *entry)
{
    if (entry->limit > 0.0f && entry->time > entry->limit)
        finish_entry(entry);
}

void func_002178D0(s16 mask)
{
    u8 *render;
    Entry *entry;
    s32 is_running = 0;

    if (D_00427A54->is_paused == 0)
        is_running = 1;
    for (entry = D_0051E650[0]; entry != (Entry *)D_0051E6D0; entry = entry->next) {
        if ((s32)entry->update > 0 && (entry->flags & mask)) {
            entry->update(entry);
            if (entry->effect != 0 && entry->effect->state < 0) {
                finish_entry(entry);
                entry->effect = 0;
            }
            if (is_running) {
                render = g_render_data_base;
                if (is_halted(render) == 0) {
                    if (is_event(render) != 0)
                        entry->time += frame_step();
                    else if (!is_side_frozen(render, entry->side))
                        entry->time += frame_step();
                    check_limit(entry);
                }
            } else {
                entry->time += frame_step();
                check_limit(entry);
            }
        }
    }
    for (entry = D_0051E650[0]; entry != (Entry *)D_0051E6D0; entry = entry->next) {
        if ((s32)entry->update == -1)
            func_0020EFC0(entry);
    }
}
