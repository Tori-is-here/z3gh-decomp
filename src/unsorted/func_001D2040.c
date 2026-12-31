#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vertex {
    f32 position[4];
    u8 unknown_10[0x10];
    f32 normal[4];
    u8 unknown_30[0x50];
} Vertex;

typedef struct Edge {
    Vertex *from;
    Vertex *to;
    Vertex *unknown_08[2];
} Edge;

typedef struct Cloth {
    u8 unknown_00[0x50];
    Edge *edges;
    Vertex *vertices;
    u8 unknown_58[0x12];
    s16 count;
    s16 columns;
    s16 rows;
} Cloth;

extern Cloth *D_0042817C;
extern f32 normalize_vector3_in_place(void *);

void func_001D2040(void)
{
    Cloth *cloth;
    Edge *edge;
    s32 j;
    f32 normal[4];
    f32 second[4];
    f32 first[4];
    Vertex *vertex;
    s32 i;

    cloth = D_0042817C;
    vertex = cloth->vertices;
    i = cloth->count;
    do {
        vu_clear(vertex->normal);
        vertex++;
        i--;
    } while (i != 0);
    edge = cloth->edges;
    for (i = 0; i < cloth->rows - 1; i++) {
        for (j = 0; j < (s32)(cloth->columns - 1); j++) {
            vu_subtract(second, edge[0].to->position, edge[0].from->position);
            vu_subtract(first, edge[1].to->position, edge[1].from->position);
            vu_cross(normal, second, first);
            vu_add(edge[0].from->normal, edge[0].from->normal, normal);
            vu_add(edge[0].to->normal, edge[0].to->normal, normal);
            vu_add(edge[1].from->normal, edge[1].from->normal, normal);
            vu_add(edge[1].to->normal, edge[1].to->normal, normal);
            vu_subtract(second, edge[2].to->position, edge[2].from->position);
            vu_cross(normal, first, second);
            vu_add(edge[1].from->normal, edge[1].from->normal, normal);
            vu_add(edge[1].to->normal, edge[1].to->normal, normal);
            vu_add(edge[2].from->normal, edge[2].from->normal, normal);
            vu_add(edge[2].to->normal, edge[2].to->normal, normal);
            edge += 4;
        }
        edge++;
    }
    vertex = cloth->vertices;
    i = cloth->count;
    do {
        normalize_vector3_in_place(vertex->normal);
        i--;
        vertex++;
    } while (i != 0);
}
