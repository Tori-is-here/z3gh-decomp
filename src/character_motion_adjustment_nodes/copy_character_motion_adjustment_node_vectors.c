#include "vu_matrix_state.h"
#include <stdint.h>
#include "motion_object.h"
#include "vu_inline.h"

void copy_character_motion_adjustment_node_vectors(void *render_record)
{
    uint8_t *node = *((uint8_t **)(((uint8_t *)render_record) + 0xAC0));
    while (node != 0) {
        vu_copy(node + 0x10, node);
        node = *((uint8_t **)(node + 0x2C));
    }
}

void update_character_motion_adjustment_nodes(void *render_record);
