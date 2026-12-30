#include "m2c_prelude.h"
#include <stddef.h>

typedef struct { s32 group, channel; f32 first_rate, second_rate; } EffectDelta;
typedef struct { s32 pad0, pad4, length, padC; } TrackKey;
typedef struct { u8 pad[0x14]; const TrackKey *keys; } TrackClip;
typedef struct {
    const void *context;
    f32 frame;
    s32 clip;
    s32 padC;
    u32 key;
    f32 rate;
    s32 enabled;
} TimelineTrack;
typedef struct {
    void *track;
    f32 frame;
    s32 pad8;
    s16 advance;
    s16 template_index;
} SampleTrack;
typedef struct {
    u8 pad[0xC];
    TimelineTrack *timeline;
    SampleTrack *sample;
} EffectDescriptor;
typedef struct {
    u8 pad0[0x10];
    EffectDescriptor *descriptor;
    u8 pad14[0x1C];
    const EffectDelta *deltas;
    u8 pad34[0x3C];
} EffectRecord;

extern f32 D_004D27E4[];
f32 func_002D83C0(const void *, f32, f32);
void process_masked_effect_track_set(void *, f32 *, f32);
void store_effect_template_block_index(s32);
void update_mapped_short_track_values(const void *, u32, f32);

void func_001F62C0(EffectRecord *object)
{
    TimelineTrack *timeline;
    SampleTrack *sample;
    EffectDescriptor *descriptor;
    s32 selector;
    u8 *base;
    const EffectDelta *entry;
    s32 group;
    u32 mask;
    u8 *p;
    f32 *x;
    f32 *y;
    s32 index;
    f32 dt;
    f32 value;
    entry = object->deltas;
    dt = *D_004D27E4;
    base = (u8 *)(&object->deltas);
    if (entry != 0) {
        group = entry->group;
        mask = 0;
        do {
            index = entry->channel;
            if (!(mask >> index & 1)) {
                p = base + (index - 6) * 4;
                x = (f32 *)(p + 0x10);
                *x += entry->first_rate * dt;
                *((f32 *)(p + 0x20)) += entry->second_rate * dt;
                value = *x;
                y = (f32 *)(p + 0x20);
                if (!(value <= 1.0f)) {
                    *x = 0.0f;
                } else {
                    if (value < 0.0f) {
                        *x = 1.0f;
                    }
                }
                value = *y;
                if (!(value <= 1.0f)) {
                    *y = 0.0f;
                } else {
                    if (value < 0.0f) {
                        *y = 1.0f;
                    }
                }
                mask |= 1u << entry->channel;
                if (mask == 0x3C00) {
                    break;
                }
            }
            ++entry;
        } while (entry->group == group);
    }
    timeline = object->descriptor->timeline;
    if (timeline != 0) {
        dt = *D_004D27E4;
        if (!(dt < 0.0f) && timeline->enabled != 0) {
            selector = timeline->clip + 1u << 16 | timeline->key;
            update_mapped_short_track_values(timeline->context, selector, timeline->frame);
            timeline->frame += timeline->rate * dt;
            if (!(timeline->frame <
                  (*((const TrackClip *const *)(((selector >> 16) - 1 << 2) + ((u32)timeline->context) + 4)))
                      ->keys[selector & 0xFFFF]
                      .length))
                timeline->frame = 0.0f;
        }
    }
    object = (EffectRecord *)object->descriptor;
    descriptor = (EffectDescriptor *)object;
    sample = descriptor->sample;
    if (sample != 0) {
        dt = *D_004D27E4;
        if (dt >= 0.0f) {
            if (((s32)descriptor->sample->track) != 0) {
                SampleTrack *current;
                store_effect_template_block_index(sample->template_index);
                current = descriptor->sample;
                process_masked_effect_track_set(current->track, 0, current->frame);
                store_effect_template_block_index(0);
            }
            if (((void *)sample->advance) != 0)
                sample->frame = func_002D83C0(sample->track, sample->frame, dt);
        }
    }
}
