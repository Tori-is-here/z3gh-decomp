#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector __attribute__((aligned(16)));

typedef struct Record {
    Vector rotation, translation, scale;
    s32 rotation_index, translation_index, scale_index, unknown_3C;
} Record;

typedef struct FactoryRecord {
    Vector rotation, translation, scale;
    u8 unknown_30[0x20];
} FactoryRecord;

typedef struct Factory {
    u8 unknown_00[0x10];
    s32 count;
    FactoryRecord *records;
} Factory;

typedef struct Motion {
    u32 unknown_000;
    Factory *factory;
    u8 unknown_008[0x40C];
    s32 flags;
    u8 unknown_418[0x98];
    s16 mapping[4][256];
} Motion;

typedef struct ParameterSet {
    s32 selector, target;
    f32 frame, previous_frame;
    Record *records;
} ParameterSet;

typedef struct ShortKey {
    s16 time;
    u16 angle[3];
} ShortKey;

typedef struct WordKey {
    s32 time;
    f32 x, y, z;
} WordKey;

typedef struct ShortTrack {
    s32 unknown_00, interpolation, count;
    ShortKey keys[1];
} ShortTrack;

typedef struct WordTrack {
    s32 unknown_00, interpolation, count;
    WordKey keys[1];
} WordTrack;

typedef struct TrackPair {
    ShortTrack *rotation;
    WordTrack *translation;
} TrackPair;

typedef struct TrackTriple {
    ShortTrack *rotation;
    WordTrack *translation, *scale;
} TrackTriple;

typedef struct Channel {
    s32 flags, unknown_04, length;
    void *table;
} Channel;

extern Channel *D_00427F6C;
extern s32 g_motion_parameter_update_mode;
extern void motion_short_angles_to_quaternion(Vector *, u16, u16, u16);
extern void lerp_motion_quaternion_shortest_arc(Vector *, const Vector *, const Vector *, f32);
extern void normalize_motion_quaternion(Vector *, const Vector *);

static inline void vu_copy(void *dst, void *src)
{
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_clear(void *dst)
{
    asm volatile {
        sqc2 vf0, 0(dst)
    }
}

static inline void vu_approach(void *dst, void *from, void *to, f32 ratio)
{
    u32 bits;
    asm volatile {
        lqc2 vf1, 0(from)
        lqc2 vf2, 0(to)
        mfc1 bits, ratio
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(dst)
    }
}

static inline void set_rotation(Vector *rotation, ShortKey *key)
{
    u16 x = key->angle[0];
    u16 y = key->angle[1];
    u16 z = key->angle[2];

    motion_short_angles_to_quaternion(rotation, x, y, z);
}

static inline void copy_scale(FactoryRecord *source, Record *record)
{
    Vector *from = &source->scale;
    Vector *to = &record->scale;

    asm volatile {
        lqc2 vf1, 0(from)
        sqc2 vf1, 0(to)
    }
}

static inline s32 has_scale(Channel *channel, s32 mapped)
{
    TrackTriple *table = channel->table;

    return table[mapped].scale != NULL;
}

/* Past the last key of a motion: the last pose, or a mix of it with the first one when the motion repeats. */
void func_0013D900(Motion *motion, ParameterSet *set)
{
    Vector first_rotation;
    Vector first;
    Channel *channel;
    s16 *mapping;
    s32 mapped, i, count, page;
    void *track;
    Record *record;
    f32 fraction;

    page = (set->selector >> 16) - 1;
    channel = D_00427F6C;
    mapping = motion->mapping[page];
    count = motion->factory->count;
    page = (s32)set->frame;
    fraction = set->frame - page;
    for (i = 0; i < count; i++) {
        mapped = mapping[i];
        if (mapped >= 0) {
            record = &set->records[i];
            if ((channel->flags & 1) &&
                (track = (channel->flags & 0x10) ? ((TrackTriple *)channel->table)[mapped].rotation
                                                 : ((TrackPair *)channel->table)[mapped].rotation) != NULL) {
                ShortKey *key = &((ShortTrack *)track)->keys[((ShortTrack *)track)->count - 1];

                set_rotation(&record->rotation, key);
                if (fraction > 0.0f && set->target == -1) {
                    set_rotation(&first_rotation, ((ShortTrack *)track)->keys);
                    lerp_motion_quaternion_shortest_arc(&record->rotation, &record->rotation, &first_rotation,
                                                        fraction);
                    normalize_motion_quaternion(&record->rotation, &record->rotation);
                }
            } else if (g_motion_parameter_update_mode != 1) {
                vu_copy(&record->rotation, &motion->factory->records[i].rotation);
            }
            if (channel->flags & 1) {
                void *selected;

                if (channel->flags & 0x10) {
                    TrackTriple *table = channel->table;

                    selected = table[mapped].translation;
                } else {
                    TrackPair *table = channel->table;

                    selected = table[mapped].translation;
                }
                track = selected;
            } else {
                track = ((WordTrack **)channel->table)[mapped];
            }
            if (track != NULL) {
                Vector *value = &record->translation;
                WordKey *key = &((WordTrack *)track)->keys[((WordTrack *)track)->count - 1];

                record->translation.x = key->x;
                record->translation.y = key->y;
                record->translation.z = key->z;
                record->translation.w = 1.0f;
                if (fraction <= 0.0f)
                    goto scale;
                if (set->target == -1) {
                    first.x = ((WordTrack *)track)->keys[0].x;
                    first.y = ((WordTrack *)track)->keys[0].y;
                    first.z = ((WordTrack *)track)->keys[0].z;
                    first.w = 1.0f;
                    if (motion->flags & 1) {
                        first.x = value->x;
                        first.z = value->z;
                    }
                    if (motion->flags & 2)
                        first.y = value->y;
                    vu_approach(value, value, &first, fraction);
                } else {
                    if (set->target == 0)
                        goto scale;
                }
            } else if (g_motion_parameter_update_mode != 1) {
                vu_clear(&record->translation);
            }
        scale:
            if ((channel->flags & 0x10) && has_scale(channel, mapped)) {
                TrackTriple *table = channel->table;
                WordKey *key;

                track = table[mapped].scale;
                key = &((WordTrack *)track)->keys[((WordTrack *)track)->count - 1];
                record->scale.x = key->x;
                record->scale.y = key->y;
                record->scale.z = key->z;
                record->scale.w = 1.0f;
                if (fraction <= 0.0f)
                    goto next;
                if (set->target == -1)
                    goto next;
            } else if (g_motion_parameter_update_mode != 1) {
                copy_scale(&motion->factory->records[i], record);
            }
        next:
            set->records[i].rotation_index = -1;
            set->records[i].translation_index = -1;
            set->records[i].scale_index = -1;
        } else if (g_motion_parameter_update_mode != 1) {
            Record *missing = &set->records[i];

            vu_copy(&missing->rotation, &motion->factory->records[i].rotation);
            vu_clear(&missing->translation);
            copy_scale(&motion->factory->records[i], missing);
        }
    }
}
