#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vertex {
    f32 position[4];
    f32 previous[4];
    f32 normal[4];
    f32 unknown_30[4];
    f32 force[4];
    f32 u;
    f32 v;
    f32 unknown_58;
    f32 unknown_5C;
    u8 unknown_60[0x14];
    s32 link_count;
    f32 weight;
    u8 unknown_7C[4];
} Vertex;

typedef struct Link {
    Vertex *first;
    Vertex *second;
    u8 unknown_08[8];
} Link;

typedef struct Cloth {
    f32 gravity[4];
    f32 wind[4];
    f32 unknown_20[4];
    f32 unknown_30[4];
    u8 unknown_40[0x10];
    Link *links;
    Vertex *vertices;
    s32 size;
    s32 link_count;
    u8 unknown_60[0xA];
    s16 vertex_count;
    s16 columns;
    s16 rows;
    f32 unknown_70;
    u8 unknown_74[4];
    s32 collider_count;
    void *colliders;
} Cloth;

extern char D_00420958[];
extern void *allocate_pool_block(s32, u32, char *, s32);
extern void *memset(void *, s32, u32);

static inline s32 get_size(s32 rows, s32 collider_count, s32 columns)
{
    s32 links = (((columns - 1) * (rows - 1)) * 2) + ((columns * (rows - 1)) + (rows * (columns - 1)));
    return (((links * (sizeof(Link))) + (sizeof(Cloth))) + ((sizeof(Vertex)) * (columns * rows))) +
           (collider_count * 0x40);
}

static inline Vertex *get_vertices(Cloth *cloth)
{
    return cloth->vertices;
}

Cloth *initialize_character_cloth_grid(s32 columns, s32 rows, s32 collider_count, Cloth *cloth)
{
    f32 u;
    Link *links;
    Link *link;
    f32 v;
    Vertex *vertex;
    s32 i;
    s32 j;
    f32 du;
    s16 vertex_count = columns * rows;
    s32 k;
    s16 link_count = (((columns - 1) * rows) + ((rows - 1) * columns)) + (((columns - 1) * (rows - 1)) * 2);
    s16 size = get_size(rows, collider_count, columns);
    f32 dv;
    if (!cloth)
        cloth = allocate_pool_block(size, 1, D_00420958, 0xA1);
    memset(cloth, 0, size);
    cloth->links = (Link *)(cloth + 1);
    links = cloth->links;
    cloth->vertices = (Vertex *)(link_count + links);
    cloth->colliders = vertex_count + get_vertices(cloth);
    cloth->size = size;
    cloth->vertex_count = vertex_count;
    cloth->columns = columns;
    cloth->rows = rows;
    cloth->link_count = link_count;
    cloth->collider_count = collider_count;
    cloth->unknown_70 = 1.0f;
    vu_clear(cloth->gravity);
    vu_clear(cloth->wind);
    vu_clear(cloth->unknown_20);
    vu_clear(cloth->unknown_30);
    link = cloth->links;
    vertex = cloth->vertices;
    i = 1;
    v = 0.0f;
    du = 1.0f / (columns - i);
    dv = 1.0f / (rows - 1);
    for (i = 0; i < rows; i++) {
        u = 0.0f;
        for (j = 0; j < columns; j++) {
            vu_clear(vertex->position);
            vu_clear(vertex->previous);
            vu_clear(vertex->unknown_30);
            vu_clear(vertex->force);
            vertex->u = u;
            vertex->v = v;
            vertex->unknown_58 = 1.0f;
            vertex->unknown_5C = 1.0f;
            vertex++;
            u += du;
            if (i < (rows - 1)) {
                link->first = &cloth->vertices[(cloth->columns * i) + j];
                link->first->link_count++;
                link->second = &cloth->vertices[(cloth->columns * (i + 1)) + j];
                link->second->link_count++;
                link++;
                if ((columns - 1) > j) {
                    link->first = &cloth->vertices[(cloth->columns * i) + j];
                    link->first->link_count++;
                    link->second = &cloth->vertices[(cloth->columns * (i + 1)) + (j + 1)];
                    link->second->link_count++;
                    link++;
                }
            }
            if (j < (columns - 1)) {
                link->first = &cloth->vertices[(cloth->columns * i) + j];
                link->first->link_count++;
                link->second = &cloth->vertices[(cloth->columns * i) + (j + 1)];
                link->second->link_count++;
                link++;
                if ((rows - 1) > i) {
                    link->first = &cloth->vertices[(j + 1) + (cloth->columns * i)];
                    link->first->link_count++;
                    link->second = &cloth->vertices[(cloth->columns * (i + 1)) + j];
                    link->second->link_count++;
                    link++;
                }
            }
        }

        v += dv;
    }

    vertex = cloth->vertices;
    for (k = 0; k < cloth->vertex_count; k++) {
        vertex->weight = 1.0f / vertex->link_count;
        vertex++;
    }

    return cloth;
}
