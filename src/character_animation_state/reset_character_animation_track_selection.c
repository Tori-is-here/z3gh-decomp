#include "character_resource_cache.h"
#include "character_model_resource.h"
#include "character_animation_state.h"
#include "character_audio_resource_request.h"
#include "character_auxiliary_resources.h"
#include "character_component_state.h"
#include "character_motion_constraints.h"
#include "motion_object.h"
#include "vu_matrix_rotation.h"
#include "vu_matrix_state.h"
#include "short_time_track_search.h"
#include "render_data_context.h"

#include <stdint.h>
#include <string.h>

extern void FUN_old_001E7070(void *animation_state, int32_t selector);
extern const uint8_t g_animation_variant_definition_data[];

typedef char CharacterResourceCacheRecord_motion_binding_must_match[
    (offsetof(CharacterResourceCacheRecord, motion_object_storage) ==
     offsetof(CharacterMotionMatrixBinding, motion_object)) ? 1 : -1];

/* Target 0x001E6560. Bind an embedded animation record to its parent object
 * and store the record's index within that object's pair of animation slots. */
void set_character_animation_parent_and_index(
    void *animation_state, void *character_object, int32_t animation_index);

extern void FUN_old_001D9EB0(void *object, uint16_t event_id);
extern void FUN_old_001F9840(int16_t count, void *event_ids,
                         uint32_t object_index);
extern void func_0024B710(uint16_t event_id, void *object);
extern int32_t FUN_old_002376B0(uint32_t animation_definition);
extern void FUN_old_001E57C0(int32_t operation, int32_t animation_slot,
                         const uint32_t operation_data[5]);

/* ELF data tables at 0x00400220 and 0x00400210, respectively. */
extern const uint32_t g_character_animation_name_groups[];

extern int32_t read_animation_i32(const uint8_t *state, uint32_t offset);

extern uint32_t read_animation_u32(const uint8_t *state, uint32_t offset);

extern int16_t read_animation_i16(const uint8_t *state, uint32_t offset);

extern uint16_t read_animation_u16(const uint8_t *state, uint32_t offset);

extern int8_t read_animation_i8(const uint8_t *state, uint32_t offset);

extern float read_animation_f32(const uint8_t *state, uint32_t offset);

/* Keep the target's fourth-row VU transfer and incoming-register restoration. */
extern asm void write_animation_offset_into_matrix(
    void *matrix, const void *offset);

/* Target 0x001E5040 (2004 release). Resolve the selected transform matrix, rotate its active
 * VU basis by the animation phase, and apply the selected offset/flag edits. */
void set_character_animation_transform(void *character_animation_state);

extern uint32_t read_motion_object_parameter_word(const MotionObject *motion,
                                                  int32_t slot);

extern void write_motion_object_parameter_word(MotionObject *motion,
                                               int32_t slot,
                                               uint32_t value);

extern uint32_t read_mapped_motion_parameter(
    const MotionObject *motion, const CharacterModelResource *resource,
    uint32_t resource_index_offset);

extern void restore_mapped_motion_parameter(
    MotionObject *motion, const CharacterModelResource *resource,
    uint32_t resource_index_offset, uint32_t value);

/* Target 0x001E5900. Refresh selected embedded constraint positions and,
 * when bit 0 is set, publish the resulting vectors into the character object. */
void apply_character_animation_constraint_transform(
    void *character_object, uint32_t selection_mask);

/* Target 0x001D0A20 (2004 release). Reset changed event context and advance time callbacks. */
void update_character_animation_event_records(
    float animation_time, void *event_record_state,
    const void *animation_context);

/* Target 0x001D0A40. Pick the first enabled type-1 event from a new context. */
void select_initial_animation_event_id(void *event_record_state,
                                       const void *animation_context);

/* Target 0x001E8290 (2004 release). Resolve the selected resource and rebind motion state. */
int32_t refresh_character_animation_resource_binding(
    void *character_animation_state);

extern int is_character_animation_track_valid(
    const MotionResourceIndexState *sample_state, uint32_t selector);

/* Target 0x001E7830. Recompute the active state mask for one animation mode. */
void update_character_animation_state_mask(void *character_animation_state,
                                           int32_t requested_mode);

/* Target 0x001E7070 (2004 release). Select the animation/resource record for one variant. */
void select_character_animation_variant(void *character_animation_state,
                                        int32_t requested_variant);

/* Target 0x001E80B0 (2004 release). Select the sequence record for the stored animation ID. */
void select_character_animation_sequence(void *character_animation_state);

/* Target 0x001E8940. Reinitialize the event and timing state for one sequence. */
void reset_character_animation_playback(void *character_animation_state);

extern void advance_animation_track_clock(uint8_t *state,
                                          const uint8_t *motion_data,
                                          uint32_t selector_offset,
                                          uint32_t clock_offset,
                                          float frame_delta,
                                          int32_t preserve_terminal_state);

/* Target 0x001E8630. Advance the main and two auxiliary animation clocks. */
void advance_character_animation_frame_state(
    void *character_animation_state, int32_t preserve_terminal_state);

/* Target 0x001E5AD0 (2004 release). Reset one embedded character animation state. */
void initialize_character_animation_state(void *animation_state);

/* Target 0x001E7E00. Clear track fields only when byte +0x66C is zero. */
void reset_character_animation_track_selection(void *animation_state)
{
    if (((int8_t)((uint8_t *)animation_state)[0x66c]) != 0) {
        return;
    }
    *((int32_t *)(((uint8_t *)animation_state) + 0x640)) = -1;
    *((uint32_t *)(((uint8_t *)animation_state) + 0x644)) = 0;
    *((uint32_t *)(((uint8_t *)animation_state) + 0x648)) = 0;
}

/* Target 0x001E7C70. Refresh the selected track and blend its current sample. */
void update_character_animation_track(void *character_animation_state);

/* Target 0x001E7E20. Request a group-0 track and transfer its matrix records. */
void select_character_animation_track(void *character_animation_state,
                                      uint32_t requested_track,
                                      uint32_t opaque_state_value);

/* Target 0x001E7BA0. Advance the selected track request to its terminal frame. */
void advance_character_animation_track_request(void *character_animation_state);

/* Target 0x001E74F0 (2004 release). Advance one character animation playback record. */
void update_character_animation_playback(void *character_animation_state);
