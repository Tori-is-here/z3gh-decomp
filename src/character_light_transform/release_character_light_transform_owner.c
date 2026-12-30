#include "character_light_transform.h"
#include "character_light_callbacks.h"

#include <stdint.h>
#include <string.h>

extern void *allocate_pool_block(uint32_t size, int allocation_class,
                                 const char *source_file, uint32_t line);
extern void release_pool_block(void *allocation);

CharacterLightTransformOwner *allocate_character_light_transform_owner(void);


CharacterLightTransformOwner *initialize_character_light_transform(
    CharacterLightSourceContext *source);


void release_character_light_transform_owner(
    CharacterLightTransformOwner *owner)
{
    if (owner != 0) {
        if (owner->transform_record != 0) {
            release_transform_record(owner->transform_record);
            owner->transform_record = 0;
        }
        release_pool_block(owner);
    }
}
