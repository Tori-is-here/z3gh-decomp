#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct ParticleNode ParticleNode;
struct ParticleNode {
    ParticleNode *next;
    ParticleNode *previous;
    u8 unknown_08[8];
    f32 position[4];
};
typedef struct Descriptor {
    u8 unknown_00[8];
    u32 flags;
    u8 unknown_0C[0x24];
    f32 offset[4];
} Descriptor;
typedef struct Emitter {
    u8 unknown_00[8];
    u32 flags;
    u8 unknown_0C[8];
    Descriptor *descriptor;
    u8 unknown_18[8];
    ParticleNode *main;
    u8 unknown_24[0x18];
    ParticleNode *first;
    u8 unknown_40[4];
    u8 end[8];
    s32 count;
} Emitter;
typedef struct EmitterLink EmitterLink;
struct EmitterLink {
    EmitterLink *next;
    s32 unknown_04;
    Emitter *emitter;
};
typedef struct EffectRecord {
    u8 unknown_00[0x10];
    f32 position[4];
    u8 unknown_20[0x10];
    EmitterLink *emitters;
} EffectRecord;

static inline void place(ParticleNode *particle, Emitter *emitter, f32 *position, s32 with_offset)
{
    if (with_offset)
        vu_add(particle->position, emitter->descriptor->offset, position);
    else
        vu_copy(particle->position, position);
}

/* Moves an effect, with the particles of its emitters that follow it. */
void func_0020C220(EffectRecord *record, f32 *position, s32 with_offset)
{
    EmitterLink *link;
    ParticleNode *particle;

    vu_copy(record->position, position);
    for (link = record->emitters; link != 0; link = link->next) {
        Emitter *emitter = link->emitter;

        if (!(emitter->flags & 0x2000) || (emitter->descriptor->flags & 0x4000000))
            continue;
        if (emitter->main != 0)
            place(emitter->main, emitter, position, with_offset);
        if (emitter->count != 0) {
            for (particle = emitter->first; (u8 *)particle != emitter->end; particle = particle->next)
                place(particle, emitter, position, with_offset);
        }
    }
}
