#include "character_animation_state.h"
#include "character_audio_resource_request.h"
#include "render_data_context.h"
#include <stdint.h>

extern void func_001B25E0(float first, float second, int32_t third);
extern void func_0021B530(float value, void *view_record);
extern void func_0022AA80(int32_t event_code, const void *event_record);
extern void func_0024B710(int64_t result, uint64_t packed_state_event);

void complete_character_action_mode_transition(void)
{
    volatile uint8_t *render_data = g_render_data_base;
    union {
        uint64_t packed;
        uint32_t words[2];
    } event;
    uint32_t mode_event[4];
    if (*((int8_t *)(render_data + 0x8AF9)) == 0) {
        return;
    }
    render_data[0x8AF9] = 0;
    render_data[0x8AED] = 0;
    reset_character_meta_control_state(0);
    func_001B25E0(0.0f, 0.2f, 0);
    event.words[1] = 4;
    event.words[0] = *((uint32_t *)(render_data + 0x8974));
    func_0024B710(-1, event.packed);
    event.words[0] = *((uint32_t *)(render_data + 0x8978));
    func_0024B710(-1, event.packed);
    mode_event[0] = -1;
    mode_event[1] = 0;
    func_0022AA80(0x2E, mode_event);
    reset_character_audio_resource_request_state(
        (CharacterAudioResourceRequestRecord
             *)(render_data + (3 + *((int32_t *)(*((uint8_t **)(render_data + 0x8974)) + 0x1350))) * 32 +
                0x5C4));
    func_0021B530(1.0f, (void *)((*((int32_t *)(*((uint8_t **)(render_data + 0x8974)) + 0x1350)) + 3) * 32 +
                                render_data + 0x5C4));
}
