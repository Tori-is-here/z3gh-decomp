#include "m2c_prelude.h"
typedef struct {
    u8 prefix[0xA];
    s16 offset;
    u8 gap[8];
    s32 total, lower;
} CountDisplay;
typedef struct {
    u8 prefix[0x60];
    void *left, *digits, *separator;
} CountTimelines;
typedef struct { u8 prefix[0x1C]; CountTimelines *timelines; } CountRenderResources;
typedef struct {
    u8 prefix[0x1164];
    const void *resource;
    CountRenderResources *resources;
} CountRenderRuntime;
typedef union {
    u128 alignment;
    struct {
        u8 prefix[0x20];
        f32 x;
        u8 gap1[0xC];
        f32 left, pad, right;
        u8 gap2[4];
        f32 u0, v0, u1, v1;
        u8 tail[0x10];
    } fields;
} CountRenderRecord;
extern CountRenderRuntime *D_00427A04;
extern const void *D_004282F8;
extern u32 D_00428300, D_004282FC, D_00427EB8;
extern void set_resource_translation_context(const void *, u32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void render_record_if_active(void *);
void func_00222230(CountDisplay *display)
{
    CountRenderRecord record;
    CountRenderRuntime *runtime;
    s32 lower;
    s32 upper;
    f32 x;
    upper = display->total + display->offset;
    lower = display->lower;
    runtime = D_00427A04;
    if (upper >= lower)
        upper -= lower;
    if (lower > 0)
        ++upper;
    {
        const void *resource = runtime->resource;
        D_004282F8 = resource;
        D_00428300 = 0x04040000;
        D_004282FC = 0;
        set_resource_translation_context(resource, 0x04040000);
    }
    D_00427EB8 = 0;
    push_render_state_record(0);
    build_render_record_from_timeline(runtime->resources->timelines->left, &record, 0.0f);
    pop_render_state_record();
    render_record_if_active(&record);
    push_render_state_record(0);
    build_render_record_from_timeline(runtime->resources->timelines->digits, &record, 0.0f);
    pop_render_state_record();
    x = record.fields.x;
    while (lower != 0) {
        s32 digit = lower % 10;
        record.fields.x = x;
        do {
            record.fields.u0 = 16.0f * (digit % 5);
            record.fields.u1 = 16.0f + record.fields.u0;
            record.fields.v0 = 20.0f * (digit / 5);
            record.fields.v1 = 20.0f + record.fields.v0;
        } while (0);
        render_record_if_active(&record);
        x -= record.fields.right - record.fields.left;
        lower /= 10;
    }

    push_render_state_record(0);
    build_render_record_from_timeline(runtime->resources->timelines->separator, &record, 0.0f);
    pop_render_state_record();
    record.fields.x = x;
    x -= record.fields.right - record.fields.left;
    render_record_if_active(&record);
    while (upper != 0) {
        s32 digit = upper % 10;
        record.fields.x = x;
        do {
            record.fields.u0 = 16.0f * (digit % 5);
            record.fields.u1 = 16.0f + record.fields.u0;
            record.fields.v0 = 20.0f * (digit / 5);
            record.fields.v1 = 20.0f + record.fields.v0;
        } while (0);
        render_record_if_active(&record);
        x -= record.fields.right - record.fields.left;
        upper /= 10;
    }
}
