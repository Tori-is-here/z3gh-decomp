#include <stdint.h>
void relocate_mad_scene_resource_block(void *resource_block)
{
    uint8_t *base = resource_block;
    int32_t i;
    int32_t j;
    uint8_t *object;
    uint32_t *entry;
    int32_t offset;
    *((uint32_t *)(base + 8)) = (uint32_t)(base + *((uint32_t *)(base + 8)));
    entry = *((uint32_t **)(base + 8));
    for (i = 0; i < *((int32_t *)(base + 4)); i++, entry++) {
        *entry = (uint32_t)(base + *entry);
        object = (uint8_t *)(*entry);
        *((uint32_t *)(object + 12)) = (uint32_t)(base + *((uint32_t *)(object + 12)));
        j = 0;
        if (0 < *((int32_t *)(object + 8))) {
            offset = 0;
            do {
                j++;
                *((uint32_t *)(*((uint8_t **)(object + 12)) + offset)) =
                    (uint32_t)(base + *((uint32_t *)(*((uint8_t **)(object + 12)) + offset)));
                offset += 4;
            } while (*((int32_t *)(object + 8)) > j);
        }
    }
}
