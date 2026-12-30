#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Attachment { u8 unknown_00[9]; s8 x, y, z; } Attachment;
typedef struct Descriptor { u32 unknown_00; Attachment attachment; } Descriptor;
typedef struct Node { f32 position[4]; f32 previous[4]; u8 *descriptor; u32 flags; u32 unknown_28; struct Node *next; } Node;
extern void save_vu_matrix_and_load_optional(void *);
extern void transform_vectors_with_vu_matrix(void *);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
void func_001DC360(u8 *character)
{
    Node *node = *(Node **)(character + 0xAC0);

    if (!node)
        return;
    save_vu_matrix_and_load_optional(0);
    do {
        u8 *descriptor = node->descriptor;
        Attachment *attachment = (Attachment *)(descriptor + 4);

        vu_copy(node->previous, node->position);
        vu_load_transform(character);
        transform_vectors_with_vu_matrix(*(u8 **)(*(u8 **)(character + 0xB88) + 0x408) + (*(s16 **)(character + 0xB8C))[*(u16 *)(descriptor + 0xA)] * 64);
        compose_vu_translation_from_three_axes(0.1f * attachment->x, 0.1f * attachment->y, 0.1f * attachment->z);
        vu_store_position(node->position);
        if (node->flags & 1) {
            vu_copy(node->previous, node->position);
            node->flags &= ~1;
        }
        node = node->next;
    } while (node);
    vu_restore_transform();
}
