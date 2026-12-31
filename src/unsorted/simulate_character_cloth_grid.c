#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vertex {
    f32 position[4];
    f32 previous[4];
    u8 unknown_20[0x20];
    f32 force[4];
    u8 unknown_50[0x18];
    f32 weight;
    u8 unknown_6C[4];
    u32 flags;
    u8 unknown_74[0xC];
} Vertex;
typedef struct Link { u8 *first; u8 *second; u8 unknown_08[8]; } Link;
typedef struct Cloth {
    f32 gravity[4];
    f32 wind[4];
    u8 unknown_20[0x24];
    f32 wind_scale;
    u8 unknown_48[8];
    Link *links;
    Vertex *vertices;
    s32 size;
    s32 link_count;
    u8 unknown_60[8];
    s16 step_count;
    s16 vertex_count;
    u8 unknown_6C[0x10];
    u8 *unknown_7C;
} Cloth;
extern Cloth *D_0042817C;
extern void func_0010AB58(void *, void *);
extern void func_0010AC98(void *, void *);
extern void queue_to_spr_dma_transfer(u32, const void *, s32, s32);
extern void queue_from_spr_dma_transfer(void *, void *, s32, s32);
extern void scale_vector4(f32, void *, const void *);
extern f32 squared_length_xyz(const void *);
extern void resolve_character_cloth_sample_collisions(void);
extern void integrate_character_cloth_vertices(void);
extern void constrain_character_cloth_layer_spacing(void);
extern void func_001D2040(void);
#define MOVE(pointer, from, to) ((pointer) = (void *)((s32)(pointer) - (s32)(from) + (s32)(to)))
static inline void move_pointers(Cloth *cloth, void *from, void *to)
{
    Link *link;
    s32 count = cloth->link_count;

    MOVE(cloth->links, from, to);
    MOVE(cloth->vertices, from, to);
    MOVE(cloth->unknown_7C, from, to);
    link = cloth->links;
    do {
        MOVE(link->first, from, to);
        MOVE(link->second, from, to);
        link++;
    } while (--count);
}
static inline void restore_pointers(Cloth *cloth, void *from, void *to)
{
    Link *link = cloth->links;
    s32 count = cloth->link_count;

    cloth->links = (Link *)((u8 *)to + ((u8 *)link - (u8 *)from));
    cloth->vertices = (Vertex *)((u8 *)to + ((u8 *)cloth->vertices - (u8 *)from));
    cloth->unknown_7C = (u8 *)to + (cloth->unknown_7C - (u8 *)from);
    do {
        link->first = (u8 *)to + (link->first - (u8 *)from);
        link->second = (u8 *)to + (link->second - (u8 *)from);
        link++;
    } while (--count);
}
static inline void apply_wind(void)
{
    Cloth *cloth = D_0042817C;
    f32 wind[4];
    f32 push[4];
    Vertex *vertex;
    s32 count;

    scale_vector4(60.0f * cloth->wind_scale, wind, cloth->wind);
    if (0.0f != squared_length_xyz(wind)) {
        vertex = cloth->vertices;
        count = cloth->vertex_count;
        do {
            if (!(vertex->flags & 1)) {
                scale_vector4(vertex->weight, push, wind);
                vu_add(vertex->force, vertex->force, push);
            }
            vertex++;
        } while (--count);
    }
}
static inline void apply_gravity(void)
{
    Vertex *vertex;
    s32 count;
    Cloth *cloth;

    cloth = D_0042817C;
    vertex = cloth->vertices;
    count = cloth->vertex_count;
    do {
        if (!(vertex->flags & 1))
            vu_add(vertex->force, vertex->force, cloth->gravity);
        vertex++;
    } while (--count);
}
static inline void keep_positions(Cloth *cloth)
{
    Vertex *vertex = cloth->vertices;
    s32 count = cloth->vertex_count;

    do {
        vu_copy(vertex->previous, vertex->position);
        count--;
        vertex++;
    } while (count);
}
void simulate_character_cloth_grid(Cloth *cloth)
{
    s32 size;
    u8 *end;
    void *target;
    void *base;
    void *start;
    s32 steps;

    if (cloth == 0)
        return;
    size = cloth->size;
    target = cloth;
    base = cloth;
    start = cloth;
    end = (u8 *)cloth + size - 1;
    func_0010AB58(cloth, end);
    queue_to_spr_dma_transfer(0, cloth, size >> 4, 1);
    cloth = (Cloth *)0x70000000;
    move_pointers(cloth, base, cloth);
    D_0042817C = cloth;
    steps = cloth->step_count;
    do {
        apply_wind();
        apply_gravity();
        resolve_character_cloth_sample_collisions();
        integrate_character_cloth_vertices();
        constrain_character_cloth_layer_spacing();
    } while (--steps);
    func_001D2040();
    keep_positions(cloth);
    restore_pointers(cloth, cloth, base);
    func_0010AC98(start, end);
    queue_from_spr_dma_transfer(target, cloth, size >> 4, 1);
}
