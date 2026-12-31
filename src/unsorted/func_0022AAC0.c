#include "m2c_prelude.h"
#include "vu_inline.h"

typedef union {
    u128 quad;
    f32 f[4];
} RenderSampleVector;

typedef struct {
    RenderSampleVector position;
    u8 opaque_tail[0x10];
} RenderPositionSample;

typedef struct {
    u8 red, green, blue, alpha;
} RenderChannels;

typedef struct {
    RenderSampleVector color;
    RenderChannels adjustment;
    s32 blend;
} RenderColorSample;

typedef struct {
    f32 x, y, rotation;
} RenderScaleSample;

typedef struct {
    s32 mode;
    u32 clip;
    u8 unused08[8];
    RenderSampleVector uv;
} RenderUVSample;

typedef struct {
    RenderSampleVector position, color;
    RenderChannels channels;
    u8 unused24[12];
    f32 position_x, position_y, rect_x, rect_y, rotation;
} RenderComposerState;

typedef struct {
    f32 angle;
    u32 flags;
    s32 blend;
    u32 clip;
    const void *resource;
    u32 resource_flags;
    s16 mode, group;
    RenderChannels channels;
    RenderSampleVector position;
    f32 x0, y0, x1, y1;
    RenderSampleVector uv, color;
} ComposedRenderRecord;

extern RenderComposerState *D_004282C0;
extern s32 *D_004282C4;
extern const void *D_004282F8;
extern u32 D_00428300;
extern s32 D_004282FC;
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);

static inline s32 saturate_add_channel(s32 x, s32 y)
{
    s32 sum = x + y;

    return sum > 255 ? 255 : sum;
}

static inline void add_vectors(void *out, void *b, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void rotate(RenderSampleVector *v, f32 angle)
{
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;

    lookup_phase_sine_cosine((s16)(s32)(32768.0f * angle / 180.0f), &sine, &cosine);
    x = v->f[0] * cosine - v->f[1] * sine;
    y = v->f[0] * sine + v->f[1] * cosine;
    v->f[0] = x;
    v->f[1] = y;
    v->f[2] = v->f[2];
    v->f[3] = 1.0f;
}

static inline void copy_channels(RenderChannels *out, RenderChannels *in)
{
    out->red = in->red;
    out->green = in->green;
    out->blue = in->blue;
    out->alpha = in->alpha;
}

static inline void add_channels(RenderChannels *out, RenderChannels base, RenderChannels addition)
{
    u8 red = saturate_add_channel(base.red, addition.red);
    u8 green = saturate_add_channel(base.green, addition.green);
    u8 blue = saturate_add_channel(base.blue, addition.blue);
    u8 alpha = saturate_add_channel(base.alpha, addition.alpha);

    out->red = red;
    out->green = green;
    out->blue = blue;
    out->alpha = alpha;
}

void func_0022AAC0(ComposedRenderRecord *record, const RenderPositionSample *position,
                   const RenderColorSample *color, const RenderScaleSample *scale, const RenderUVSample *uv)
{
    RenderPositionSample transformed;
    vu_copy(&record->uv, (void *)(&uv->uv));
    record->mode = (s16)uv->mode;
    record->clip = uv->clip;
    record->blend = color->blend;
    record->resource = D_004282F8;
    record->resource_flags = D_00428300;
    record->group = (s16)D_004282FC;
    if (!((*D_004282C4) & 0x20)) {
        if (1.0f != D_004282C0->rect_x) {
            record->x0 *= D_004282C0->rect_x;
            record->x1 *= D_004282C0->rect_x;
        }
        if (1.0f != D_004282C0->rect_y) {
            record->y0 *= D_004282C0->rect_y;
            record->y1 *= D_004282C0->rect_y;
        }
    }
    if (1.0f != scale->x) {
        record->x0 *= scale->x;
        record->x1 *= scale->x;
    }
    if (1.0f != scale->y) {
        record->y0 *= scale->y;
        record->y1 *= scale->y;
    }
    transformed = *position;
    if (!(*D_004282C4 & 0x20)) {
        f32 rotation = D_004282C0->rotation;
        f32 zero = 0.0f;

        if (rotation != zero)
            rotate(&transformed.position, rotation);
        if (1.0f != D_004282C0->position_x)
            transformed.position.f[0] *= D_004282C0->position_x;
        if (1.0f != D_004282C0->position_y)
            transformed.position.f[1] *= D_004282C0->position_y;
    }
    if (!(*D_004282C4 & 8)) {
        if (*D_004282C4 & 0x40)
            vu_copy(&record->position, D_004282C0);
        else
            add_vectors(&record->position, &transformed, D_004282C0);
    }
    record->angle = scale->rotation + D_004282C0->rotation;
    if (!(*D_004282C4 & 0x10)) {
        if (*D_004282C4 & 0x80) {
            vu_copy(&record->color, &D_004282C0->color);
            copy_channels(&record->channels, &D_004282C0->channels);
        } else {
            vu_multiply(&record->color, (void *)color, &D_004282C0->color);
            add_channels(&record->channels, D_004282C0->channels, color->adjustment);
        }
    } else {
        record->color.f[0] = color->color.f[0];
        record->channels.red = color->adjustment.red;
        record->color.f[1] = color->color.f[1];
        record->channels.green = color->adjustment.green;
        record->color.f[2] = color->color.f[2];
        record->channels.blue = color->adjustment.blue;
        record->color.f[3] = color->color.f[3];
        record->channels.alpha = color->adjustment.alpha;
    }
}
