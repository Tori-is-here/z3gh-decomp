#include "character_main_task.h"
#include <stdint.h>
#include "character_motion_proximity_event.h"
#include "render_data_context.h"
#include "vector_math.h"
extern void *func_001EAB70(void);
extern int32_t process_character_motion_event_response(void *, CharacterMotionProximityEvent *, int32_t);

void find_character_motion_event_proximity(void *character_record)
{
    uint8_t *context = (uint8_t *)g_render_data_base;
    uint8_t *character = character_record;
    CharacterMotionProximityEvent *event = func_001EAB70();
    if (*((int32_t *)(context + 0x8938)) != 4 && *((int32_t *)(context + 0x8938)) != 5) {
        return;
    }
    if (*((int8_t *)(context + 0x8AEE))) {
        if (!(*((int8_t *)(context + 0x8AEF)))) {
            return;
            do {
                if (!(event->flags & 2) && !(event->flags & 0x10) &&
                    event->owner_id != *((int32_t *)(character + 0x1350)) && event->callback) {
                    int32_t i;
                    int32_t offset;
                    uint8_t *point;
                    for (i = 0, offset = 0, point = character; i < 22; ++i, offset += 4, point += 16) {
                        float radius = *((float *)(*((uint8_t **)(character + 0xBB4)) + offset + 0x18));
                        if (radius > 0.0f) {
                            float distance = squared_distance_between_xyz_points(
                                (const float *)(point + 0x650), (const float *)event);
                            float combined = event->radius +
                                             *((float *)(*((uint8_t **)(character + 0xBB4)) + offset + 0x18));
                            if (distance <= combined * combined) {
                                process_character_motion_event_response(character, event, i);
                                return;
                            }
                        }
                    }
                }
                event = event->next;
            test_event:;

            } while (event);
            return;
        }
        goto test_event;
    }
}
