#include "m2c_prelude.h"
extern void *memset(void *, s32, u32);

typedef struct MotionTable {
    u8 unknown_00[4];
    void *entries;
} MotionTable;

typedef struct Owner {
    u8 unknown_0000[0xB88];
    MotionTable *motions;
    u8 unknown_0B8C[0x7C4];
    s32 side;
} Owner;

typedef struct Effect {
    u8 unknown_00[0x20];
    s32 textures;
    s32 unknown_24;
    s32 unknown_28;
    s32 unknown_2C;
    f32 scale;
    f32 duration;
    u8 unknown_38[0x28];
    s32 unknown_60;
    s32 unknown_64;
    s16 motion;
    u8 unknown_6A[0x1A];
    s16 kind;
} Effect;

typedef struct Request {
    u8 unknown_00[0x10];
    Owner *owner;
    f32 time;
    u8 unknown_18[8];
    s32 unknown_20;
    s32 unknown_24;
    u8 unknown_28[4];
    s16 flags;
    s16 kind;
} Request;
struct Context;

typedef struct Tcb {
    u8 unknown_00[0x30];
    struct Context *context;
} Tcb;

typedef struct Context {
    Effect *effect;
    s32 textures;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    Owner *owner;
    Tcb *tcb;
    u8 unknown_1C[4];
    f32 time;
    f32 limit;
    f32 duration;
    u8 unknown_2C[0xC];
    s16 flags;
    u8 unknown_3A[4];
    s16 slot;
    u8 unknown_40[8];
    s32 unknown_48;
    s32 unknown_4C;
    u8 unknown_50[0xE];
    s16 motion;
} Context;

typedef struct Instance {
    u8 unknown_00[8];
    void (*update)(struct Instance *);
    void (*retire)(struct Instance *);
    u8 unknown_10[8];
    f32 unknown_18;
    u8 unknown_1C[4];
    Context context;
} Instance;

typedef struct Shared {
    u8 unknown_0000[0x4D80];
    s32 next_slot;
    s16 count;
} Shared;

extern Shared *g_shared_state_mask_context;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern Instance *g_active_atr_effect_slots[];
extern void (*D_0040F5E0[])(Context *);
extern char D_00426718[];
extern Instance *func_00217720(s16, s16);
extern void func_002176E0(Instance *);
extern void func_0020F100(s16, char *);
extern s32 find_motion_factory_entry(void *, const char *);
extern Tcb *register_tcb(void *, void *, s32, s32, s32, void *);
extern void func_002D1F80(Instance *);
extern void func_002D1EC0(Instance *);
extern void func_002D1EF0(void *);

static inline f32 get_time_scale(void)
{
    f32 scale;
    if (g_render_data_base != NULL)
        scale = *(f32 *)(g_render_data_base + 0x8930);
    else
        scale = D_00428074 != 3 ? 1.0f : 1.2f;
    return scale;
}

static inline s32 get_side(Request *request)
{
    return (request->flags & 0x2000) ? 0 : request->owner->side;
}

static inline void load_motion(Effect *effect, Context *context)
{
    char name[32];
    context->unknown_10 = effect->unknown_2C;
    func_0020F100(effect->motion, name);
    context->motion = find_motion_factory_entry(context->owner->motions->entries, name);
}

static inline void create_tcb(Context *context)
{
    context->tcb = register_tcb(func_002D1EF0, NULL, 0x3780, 0x400, 0x40000, D_00426718);
    context->tcb->context = context;
}

/* Starts an effect: takes a free instance, fills in its context and gives it a slot. */
void dispatch_atr_effect(Effect *effect, Request *request)
{
    Instance *instance;
    Context *context;
    s32 *slot;
    g_shared_state_mask_context->count++;
    instance = func_00217720(get_side(request), request->kind);
    if (instance == NULL)
        return;
    {
        instance->update = func_002D1F80;
        instance->retire = func_002D1EC0;
        instance->unknown_18 = -1.0f;
        context = &instance->context;
        memset(context, 0, sizeof(Context));
        if (request->time) {
            f32 scale = get_time_scale();
            context->time = context->limit = request->time * scale;
        } else {
            f32 scale = get_time_scale();
            context->time = context->limit = effect->scale * scale;
        }
        if (request->flags & 0x4000) {
            context->unknown_48 = request->unknown_20;
            context->unknown_4C = request->unknown_24;
        } else {
            context->unknown_48 = effect->unknown_60;
            context->unknown_4C = effect->unknown_64;
        }
        context->owner = request->owner;
        context->slot = g_shared_state_mask_context->next_slot;
        context->effect = effect;
        context->duration = effect->duration;
        context->textures = effect->textures;
        context->unknown_08 = effect->unknown_24;
        context->unknown_0C = effect->unknown_28;
        if (effect->kind == 2)
            load_motion(effect, context);
        else if (effect->kind == 3)
            context->flags |= 0x80;
        if (g_active_atr_effect_slots[context->slot] != NULL)
            func_002176E0(g_active_atr_effect_slots[context->slot]);
        g_active_atr_effect_slots[context->slot] = instance;
        if (!(request->flags & 0x2000))
            create_tcb(context);
        D_0040F5E0[context->effect->kind](context);
        g_shared_state_mask_context->next_slot++;
        slot = &g_shared_state_mask_context->next_slot;
        if (*slot > 4)
            *slot = 0;
    }
}
