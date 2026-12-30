#include "character_audio_resource_request.h"

#include "audio_routes.h"
#include "character_animation_action_record.h"
#include "character_animation_state.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"

#include <stdint.h>

extern const uint8_t g_animation_variant_definition_data[];
extern uint32_t advance_pseudorandom_state(int32_t step_count);
extern uint32_t next_default_context_random31(void);
extern void func_00145710(int32_t *record);
extern void func_001EA470(float transition_start, float transition_end,
                         int32_t character_group, int32_t action_id,
                         int32_t flags, int32_t *active_action_record);
/* Target 0x001DAE40. Mark all four words of the per-character action record
 * as empty before the character's animation/action state is initialized. */
void reset_character_animation_action_record(void *character_state);

/* Target 0x0021B570. Release a pending route when its selector is one of the
 * five configured routes, then clear the request record's observed state. */
void reset_character_audio_resource_request_state(
    CharacterAudioResourceRequestRecord *record);

/* Target 0x0021B860. Mode zero resets request slots 2 through 4; a nonzero
 * mode resets all five active slots and the adjacent shared request record. */
void reset_character_audio_resource_requests(int32_t reset_all);

/* Target 0x0021B990. Reset per-record gain factors for the selected
 * character slots, then restore the shared route gains from global values. */
void reset_character_audio_route_gains(int32_t reset_all);

/* Target 0x0021BD10. Install the five per-route request defaults, enable
 * routes 2 through 4, and clear the adjacent shared request state. */
void initialize_character_audio_resource_requests(void);

/* Target 0x0021BB00. Reset routes 2..4 and retire their fade tasks. If the
 * signed mode at render-data +0x7e6 is negative, re-arm the selected route's
 * ADX fade task when a route index is pending. Otherwise dispatch the table
 * resource selected by that mode. The 0x44f494 table is still only identified
 * by its use as a pointer table; its semantic owner is unresolved. */
void teardown_character_audio_resource_requests(void);

/* Target 0x0021B0B0. Apply or cancel a resource request on the current audio
 * route. When switching the active route, fade the two request records in
 * opposite directions and remember which route is pending. The shared route
 * records overlap the 0x5c4 and 0x5e4 render-data regions. */
void dispatch_character_audio_fade_resource(uint32_t resource_key);

/* Target 0x0021A7F0. Interpolate a route gain over the fade duration, apply
 * the scaled route gain, and advance request state 1/2 to state 3. On fade
 * completion, a fade to zero resets the associated request before the TCB is
 * retired; a fade to one simply retires the TCB. */
void update_character_audio_fade_task(CharacterAudioFadeTaskContext *task);

/* Target 0x0021ADE0. Reuse the route's fade TCB when present or register one,
 * then replace its route pointer, starting gain, destination bits, elapsed
 * time, and duration. The scalar arguments are kept as words because the
 * target stores their incoming IEEE-754 representations directly. */
void configure_character_audio_fade_task(
    uint32_t destination_gain_bits, uint32_t duration_bits,
    CharacterAudioResourceRequestRecord *record);

/* Target 0x00218CD0 (2004 release). Select a resource from the current animation-mode
 * variant row, request it on the automatic route, then advance the shared
 * route transition and restore its gain factor. Negative selections use the
 * default runtime-context random stream. */
int32_t select_character_audio_variant_and_request(
    int32_t variant_index, int32_t requested_selection);

/* Target 0x0021B000. Reuse or create the pending route's ADX fade task,
 * configure it to fade from the route's current factor to zero over 120
 * frames, store it on the route record, and clear the pending-route slot. */
extern void func_0021A7F0();
extern char D_004219E8[];
void configure_pending_character_audio_route_fade(void)
{
    volatile uint8_t *const render_data = g_render_data_base;
    const int32_t pending_route = *((volatile int32_t *)(render_data + 0x684u));
    CharacterAudioResourceRequestRecord *route;
    CharacterAudioFadeTaskContext *task;
    if (pending_route <= -1)
        return;
    route = (void *)(render_data + 0x5c4u + pending_route * 0x20u);
    if (route->unknown_1c != 0) {
        task = (CharacterAudioFadeTaskContext *)route->unknown_1c;
    } else {
        task = (void *)register_tcb((uintptr_t)func_0021A7F0, 0u, 0x4080u, 0x20u, 0x00800002u, D_004219E8);
    }
    task->request_record_30 = route;
    task->route_gain_factor_34 = route->route_gain_factor_00;
    task->destination_gain_38 = 0.0f;
    task->elapsed_3c = 0.0f;
    task->duration_40 = 120.0f;
    route->unknown_1c = (uintptr_t)task;
    *((volatile int32_t *)(render_data + 0x684u)) = -1;
}

/* Target 0x0021B460. Negative modes fade the pending route down and clear
 * its selector. Nonnegative modes index the mode-to-resource table and pass
 * the selected resource key to the shared fade dispatcher. */
void dispatch_character_audio_fade_mode(int32_t mode);

/* Target 0x0021BAF0. Clear the shared slot for the ADX stop-check TCB. */
void clear_character_audio_stop_check_task(void);

/* Target 0x0021BCA0. Retire the ADX stop-check TCB if one is registered,
 * then clear its shared pointer slot. */
void retire_character_audio_stop_check_task(void);

/* Target 0x0021BCD0. Register the ADX stop-check callback TCB and retain its
 * pointer in the shared task slot. */
void register_character_audio_stop_check_task(void);

/* Target 0x0021A990. For each of the five request records, query the route
 * only when its selector is valid and its transition is complete. When the
 * route reports an idle/finished ADXT state (0 or 5), release it and clear
 * the request fields. */
void clear_completed_character_audio_requests(void);

/* Target 0x0021B6B0. Validate the category/selection pair, request its
 * resource on the chosen route, and publish the observed transition fields. */
void configure_character_audio_resource_request(
    CharacterAudioResourceRequestRecord *record,
    int32_t category, int32_t selection, int32_t route_index);

/* Target 0x00219410 (2004 release). Start the selected request, then advance state 1 or 2
 * to state 3 while turning its associated audio route off. */
void begin_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record,
    int32_t category, int32_t selection, int32_t route_index);

/* Target 0x00219470 (2004 release). Advance an already-configured request from state 1 or
 * state 2 to state 3 and turn its associated audio route off. */
void advance_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record);

/* Target 0x001DAA10. Resolve the current animation selection, then dispatch
 * the signed event value through the three observed resource-action ranges. */
void dispatch_character_animation_resource_event(
    void *character_state, int32_t event_value);

/* Target 0x001D9EB0 (2004 release). Resolve the random-action encodings used by animation
 * events, reset the old action/track state, then start the selected action. */
void dispatch_character_animation_action(void *character_state,
                                         int32_t action_id);
