#include "m2c_prelude.h"
#define RELOCATE(type, pointer) ((pointer) = (type)(base + (s32)(pointer)))

typedef struct Mesh {
    u8 unknown_00[0x10];
    void *vertices;
    void *vertex_info;
    void *normals;
    void *normal_info;
} Mesh;

typedef struct Skin {
    u8 unknown_00[0x18];
    void *first;
    void *first_info;
    void *second;
    void *second_info;
    void *third;
    void *third_info;
} Skin;

typedef struct Palette {
    u8 unknown_00[8];
    void *colors;
    void *color_info;
} Palette;

typedef struct Node {
    s32 unknown_00;
    Mesh *first;
    Mesh *second;
    Skin *skin;
    Palette *palette;
    s32 unknown_14;
    void *extra;
} Node;

typedef struct Graph {
    u8 unknown_00[0x10];
    s32 tree_count;
    void **trees;
    s32 count;
    Node **nodes;
    void **names;
    void **links;
} Graph;

extern void *allocate_16byte_aligned_block(s32);
extern void *memset(void *, s32, u32);
extern void relocate_resource_pointer_tree(s32, void *);

/* Turns the offsets inside a loaded resource graph into addresses, once, and binds its textures and models.
 */
void relocate_resource_graph(void *data)
{
    s32 base = (s32)data;
    Graph *graph = data;
    s32 i;
    Mesh **firsts = allocate_16byte_aligned_block(graph->count * 4);
    Mesh **seconds = allocate_16byte_aligned_block(graph->count * 4);
    Skin **skins = allocate_16byte_aligned_block(graph->count * 4);
    Palette **palettes = allocate_16byte_aligned_block(graph->count * 4);
    memset(firsts, 0, graph->count * 4);
    memset(seconds, 0, graph->count * 4);
    memset(skins, 0, graph->count * 4);
    memset(palettes, 0, graph->count * 4);
    if ((s32)graph->nodes != 0) {
        RELOCATE(Node **, graph->nodes);
        for (i = 0; i < graph->count; i++) {
            Node **slot = &graph->nodes[i];
            s32 is_new;
            if (*slot != 0) {
                RELOCATE(Node *, *slot);
                if ((*slot)->first != 0) {
                    RELOCATE(Mesh *, (*slot)->first);
                    {
                        is_new = 1;
                        if (*(void **)firsts != 0) {
                            void *value = (*slot)->first;
                            void **scan = (void **)firsts;
                            do {
                                if (*scan == value) {
                                    is_new = 0;
                                    break;
                                }
                                scan += 2;
                            } while (*scan != 0);
                        }
                        if (is_new) {
                            Mesh *item = (*slot)->first;
                            if (item->vertex_info != 0) {
                                RELOCATE(void *, item->vertex_info);
                                RELOCATE(void *, item->vertices);
                            }
                            if (item->normal_info != 0) {
                                RELOCATE(void *, item->normal_info);
                                RELOCATE(void *, item->normals);
                            }
                            firsts[i] = item;
                        }
                    }
                }
                if ((*slot)->second != 0) {
                    RELOCATE(Mesh *, (*slot)->second);
                    {
                        is_new = 1;
                        if (*(void **)seconds != 0) {
                            void *value = (*slot)->second;
                            void **scan = (void **)seconds;
                            do {
                                if (*scan == value) {
                                    is_new = 0;
                                    break;
                                }
                                scan += 2;
                            } while (*scan != 0);
                        }
                        if (is_new) {
                            Mesh *item = (*slot)->second;
                            if (item->vertex_info != 0) {
                                RELOCATE(void *, item->vertex_info);
                                RELOCATE(void *, item->vertices);
                            }
                            if (item->normal_info != 0) {
                                RELOCATE(void *, item->normal_info);
                                RELOCATE(void *, item->normals);
                            }
                            seconds[i] = item;
                        }
                    }
                }
                if ((*slot)->skin != 0) {
                    RELOCATE(Skin *, (*slot)->skin);
                    {
                        is_new = 1;
                        if (*(void **)skins != 0) {
                            void *value = (*slot)->skin;
                            void **scan = (void **)skins;
                            do {
                                if (*scan == value) {
                                    is_new = 0;
                                    break;
                                }
                                scan += 2;
                            } while (*scan != 0);
                        }
                        if (is_new) {
                            Skin *item = (*slot)->skin;
                            if (item->first_info != 0) {
                                RELOCATE(void *, item->first_info);
                                RELOCATE(void *, item->first);
                            }
                            if (item->third_info != 0) {
                                RELOCATE(void *, item->third_info);
                                RELOCATE(void *, item->third);
                            }
                            if (item->second_info != 0) {
                                RELOCATE(void *, item->second_info);
                                RELOCATE(void *, item->second);
                            }
                            skins[i] = item;
                        }
                    }
                }
                if ((*slot)->palette != 0) {
                    RELOCATE(Palette *, (*slot)->palette);
                    {
                        is_new = 1;
                        if (*(void **)palettes != 0) {
                            void *value = (*slot)->palette;
                            void **scan = (void **)palettes;
                            do {
                                if (*scan == value) {
                                    is_new = 0;
                                    break;
                                }
                                scan += 2;
                            } while (*scan != 0);
                        }
                        if (is_new) {
                            Palette *item = (*slot)->palette;
                            RELOCATE(void *, item->color_info);
                            RELOCATE(void *, item->colors);
                            palettes[i] = item;
                        }
                    }
                }
                if ((*slot)->extra != 0)
                    RELOCATE(void *, (*slot)->extra);
            }
        }
    }
    if ((s32)graph->names != 0) {
        RELOCATE(void **, graph->names);
        for (i = 0; i < graph->count; i++) {
            if (graph->names[i] != 0)
                RELOCATE(void *, graph->names[i]);
        }
    }
    if ((s32)graph->links != 0) {
        RELOCATE(void **, graph->links);
        for (i = 0; i < graph->count; i++) {
            if (graph->links[i] != 0)
                RELOCATE(void *, graph->links[i]);
        }
    }
    if (graph->trees != 0) {
        RELOCATE(void **, graph->trees);
        for (i = 0; i < graph->tree_count; i++) {
            void **tree = &graph->trees[i];
            if (*tree != 0) {
                RELOCATE(void *, *tree);
                relocate_resource_pointer_tree(base, *tree);
            }
        }
    }
}
