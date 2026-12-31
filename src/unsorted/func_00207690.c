#include "m2c_prelude.h"
#include "vu_inline.h"

typedef union {
    u128 align16;
    f32 v[4];
    u32 words[4];
} Quad;
typedef struct Particle Particle;
typedef struct ParticleLink ParticleLink;
typedef struct ParticleOwner ParticleOwner;

struct ParticleLink {
    ParticleLink *next;
    ParticleLink *prev;
};

struct Particle {
    ParticleLink link;
    f32 life;
    u32 flags;
    Quad position, velocity, vector0, vector1;
    f32 left, top, right, bottom;
    f32 scalar0, scalar1, scalar2;
    f32 frame_age;
    s32 frame;
};

typedef struct {
    f32 duration;
    f32 left, top, right, bottom;
} Frame;

typedef struct {
    u32 header;
    s32 count;
    Frame frames[];
} FrameTable;

typedef struct {
    u8 pad00[8];
    u32 flags;
    u8 pad0C[0x44];
    f32 duration;
    u8 pad54[8];
    f32 begin0, end0, begin1, end1, begin2, end2;
    u8 pad74[0xc];
    Quad start0, finish0, start1, finish1;
    u8 padC0[0x18];
    f32 increment_x, increment_y;
    u8 frame_table_bytes[];
} ParticleDescriptor;

struct ParticleOwner {
    u8 pad00[0x14];
    ParticleDescriptor *descriptor;
    u8 pad18[4];
    ParticleOwner *nested_owner;
    u8 pad20[0x1c];
    ParticleLink anchor;
    ParticleLink sentinel;
    s32 count;
};

extern void scale_vector4(f32 scale, f32 destination[4], const f32 source[4]);
extern void attach_nested_descriptor_runtime_instance(ParticleOwner *, Particle *);
extern f32 D_004D3468[], D_004D346C[];
extern s32 D_0042825C;
extern void *D_004DBF00[2048];

s32 func_00207690(ParticleOwner *owner)
{
    ParticleDescriptor *d = owner->descriptor;
    ParticleLink *link = owner->anchor.next;
    ParticleLink *sentinel = &owner->sentinel;
    Quad change;
    Particle *p;
    f32 life;
    f32 duration;
    f32 fraction;
    while (link != sentinel) {
        p = (Particle *)link;
        p->life += D_004D3468[0];
        p->flags &= ~1u;
        life = p->life;
        duration = d->duration;
        fraction = life / duration;
        if (life <= 0.0f) {
            p->flags |= 1u;
        } else {
            Quad *dest;
            Quad *scaled;
            scale_vector4(D_004D346C[0], change.v, p->velocity.v);
            dest = &p->position;
            scaled = &change;
            vu_add(dest, dest, scaled);

            if ((!(duration < 0.0f)) && (!(p->life < duration))) {
                if (owner->nested_owner != 0)
                    attach_nested_descriptor_runtime_instance(owner, p);
                p->link.prev->next = p->link.next;
                p->link.next->prev = p->link.prev;
                owner->count--;
                D_004DBF00[D_0042825C] = p;
                ++D_0042825C;
                if (D_0042825C >= 0x800)
                    D_0042825C = 0;
            } else {
                if (d->flags & 4u)
                    p->scalar0 = (d->begin0 * (1.0f - fraction)) + (d->end0 * fraction);
                if (d->flags & 8u) {
                    f32 inv = 1.0f - fraction;
                    p->scalar1 = (d->begin1 * inv) + (d->end1 * fraction);
                    p->scalar2 = (d->begin2 * inv) + (d->end2 * fraction);
                }
                if (d->flags & 0x10u) {
                    Quad *out = &p->vector0;
                    Quad *first = &d->start0;
                    Quad *second = &d->finish0;
                    u32 fraction_bits;
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 fraction_bits, fraction
                        qmtc2 fraction_bits, vf3
                        vsub.xyzw vf2, vf2, vf1
                        vaddax.xyzw ACC, vf1, vf0
                        vmaddx.xyzw vf2, vf2, vf3
                        sqc2 vf2, 0(out)
                    }

                    first = &d->start1;
                    second = &d->finish1;
                    out = &p->vector1;
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 fraction_bits, fraction
                        qmtc2 fraction_bits, vf3
                        vsub.xyzw vf2, vf2, vf1
                        vaddax.xyzw ACC, vf1, vf0
                        vmaddx.xyzw vf2, vf2, vf3
                        sqc2 vf2, 0(out)
                    }
                }
                if (d->flags & 0x8000u) {
                    const FrameTable *table = (const FrameTable *)d->frame_table_bytes;
                    const Frame *row;
                    if (!(p->flags & 2u)) {
                        p->frame_age += D_004D3468[0];
                        if (!(p->frame_age < table->frames[p->frame].duration)) {
                            s32 n;
                            p->frame_age = 0.0f;
                            p->frame++;
                            n = table->count;
                            if (p->frame == n) {
                                if (d->flags & 0x10000u)
                                    p->frame = 0;
                                else {
                                    p->frame = n - 1;
                                    p->flags |= 2u;
                                }
                            }
                        }
                    }
                    row = &table->frames[p->frame];
                    p->left = row->left;
                    p->top = row->top;
                    p->right = row->right;
                    p->bottom = row->bottom;
                    if (p->flags & 8u) {
                        f32 tmp = p->left;
                        p->left = p->right;
                        p->right = tmp;
                    }
                    if (p->flags & 0x10u) {
                        f32 tmp = p->top;
                        p->top = p->bottom;
                        p->bottom = tmp;
                    }
                } else if (d->flags & 0x4000u) {
                    f32 step = D_004D346C[0];
                    f32 dx = d->increment_x * step;
                    f32 dy = d->increment_y * step;
                    if (p->flags & 8u)
                        dx = -dx;
                    if (p->flags & 0x10u)
                        dy = -dy;
                    p->left += dx;
                    p->top += dy;
                    p->right += dx;
                    p->bottom += dy;
                }
            }
        }
        link = p->link.next;
    }

    return 0;
}
