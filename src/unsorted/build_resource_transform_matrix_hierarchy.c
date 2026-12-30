#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Node { u8 unknown_00[0x10]; f32 position[4]; u8 unknown_20[0x18]; struct Node *child, *next; } Node;
extern void **D_00427F70;
extern u8 *D_00427F80;
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void transform_vectors_with_vu_matrix(void *);
extern void apply_quaternion_transform_to_vu_matrix(Node *, void *);
void build_resource_transform_matrix_hierarchy(Node *node)
{
    void *unused;
    push_vu_register_state(0);
    while (node != 0) {
        void *matrix = *D_00427F70;
        asm { pref 0, 0(unused) }
        vu_translate(node->position);
        if (matrix != 0)
            transform_vectors_with_vu_matrix(matrix);
        else
            apply_quaternion_transform_to_vu_matrix(node, 0);
        vu_store_transform(D_00427F80);
        D_00427F70++;
        D_00427F80 += 0x40;
        if (node->child != 0)
            build_resource_transform_matrix_hierarchy(node->child);
        node = node->next;
        copy_vu_matrix_stack_top_or_load(0);
    }
    pop_vu_register_states(1);
}
