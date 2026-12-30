#include <stdint.h>

#include "character_animation_state.h"
#include "character_resource_component_binding.h"
#include "character_render_component_requests.h"
#include "character_render_resource_refresh.h"
#include "character_resource_context.h"
#include "render_data_context.h"

extern void func_0012CCB0(void *address);
extern void *func_001A7190(void *resource, int32_t index);
extern void *queue_file_read_by_id(uint32_t file_id, void *destination,
                                   int work_option);
extern void release_file_request(void *request, int release_option);
extern void release_file_work_reference(void *work_reference);
extern void func_001CBA70(void *resource_context);
extern void reset_character_shot_control_runtime(void);
extern void reset_character_animation_record_resources(
    void *character_state, int32_t reset_resources);
extern void retire_tcb_records_by_masks(uint32_t match_mask,
                                       uint32_t match_value,
                                       int32_t retire_active);

/* Target 0x001C8860 (2004 release). Resolve the slot's context when absent, then queue its
 * pending file read. A new request takes precedence over the context view. */
void *request_character_render_slot_resource(void *character_state,
                                             int32_t slot_index);

/* Target 0x001C9C10. Queue one slot's selected component file when the slot
 * has neither a completed payload nor an outstanding request. */
void *queue_character_render_slot_component_file_request_if_idle(
    void *character_state, int32_t slot_index);

/* Target 0x001C9CC0. Initialize a slot's metadata and resource context from
 * the selected variant, then publish its context and selected view. */
void *create_character_render_slot_resource_context(
    void *character_state, int32_t slot_index, int32_t selected_meta_index,
    int32_t configuration_value, int32_t source_row);

/* Target 0x001C9780. Turn one queued slot-component request into its work
 * payload and four looked-up resource addresses. */
void update_character_slot_component_request(void *character_state,
                                             int32_t slot_index);

/* Target 0x001C9510. Release one slot's pending file request or its completed
 * work reference, then clear the corresponding slot-component fields. */
void release_character_slot_component_request(void *character_state,
                                              int32_t slot_index);

/* Target 0x001C8340 (2004 release). Release both shared component requests and all eight
 * character render-slot contexts, including their per-slot file records. */
void release_character_render_component_requests(void *character_state);

/* Target 0x001CA0E0. Release each active character's render-component
 * requests using the shared render-record stride. */
void release_active_character_render_component_requests(void);

/* Target 0x001C8EE0 (2004 release). Tear down each active record's render requests, reset
 * its animation resources, retire the transition tasks, then rebuild the
 * character render records. */
void teardown_character_render_records_and_reinitialize(void);

/* Target 0x001CA190. Tear down each active record's render requests, reset
 * its animation resources, and retire the transition tasks. */
extern void release_character_animation_rpc_state_if_active(void *), func_001E3CE0(void *), release_character_animation_pending_request(void *);
void teardown_character_render_records(void)
{
    uint8_t *base = (uint8_t *)g_render_data_base;
    uint8_t *first = base + 0x830;
    int32_t index;
    int32_t other;
    for (index = 0; index < *((int32_t *)(base + 0x8918)); index++) {
        uint8_t *record = first + index * 0x2030;
        release_unselected_character_render_contexts(record, -1);
        release_unselected_character_slot_requests(record, -1);
    }

    reset_character_shot_control_runtime();
    for (other = 0; other < *((int32_t *)(base + 0x8918)); other++) {
        uint8_t *record = first + other * 0x2030;
        reset_character_animation_record_resources(record, 1);
        release_character_animation_rpc_state_if_active(record);
        func_001E3CE0(record);
        release_character_animation_pending_request(record);
    }

    retire_tcb_records_by_masks(0x20u, 0x40000000u, 1);
}

/* Target 0x001C9700. Refresh one slot's component request and, when its
 * render context is not yet initialized, set up animation and resource state. */
void refresh_character_slot_resource_state(void *character_state,
                                           int32_t slot_index);

/* Target 0x001C9270. Release pending component requests for slots 1-7 while
 * preserving the three selected indices and the caller-specified index. */
void release_unselected_character_slot_requests(
    void *character_state, int32_t preserve_index);

/* Target 0x001C80E0 (2004 release). Release non-selected render contexts, refreshing either
 * embedded animation binding first when it points at a context being freed. */
void release_unselected_character_render_contexts(
    void *character_state, int32_t preserve_index);

/* Target 0x001C9460. Release one render context and its component request
 * record, preserving animation bindings that still reference that context. */
void release_character_render_slot(void *character_state,
                                   int32_t slot_index);

/* Target 0x001C9420. Apply the context sweep and request sweep in target
 * order, preserving the caller's selected index in both passes. */
void release_character_render_context_and_components(
    void *character_state, int32_t preserve_index);
