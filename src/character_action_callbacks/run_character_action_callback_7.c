#include "character_action_callbacks.h"

#include "character_animation_state.h"
#include "character_pair_link.h"

#include <stdint.h>

#define CHARACTER_ACTION_CALLBACK_4 0x00421D80u
#define CHARACTER_ACTION_SHARED_CONTEXT 0x00428160u

extern void apply_collision_scene_action(int32_t first, int32_t second);
extern void func_00217620(int32_t first, int32_t second);
extern void func_00217390(void);
extern void func_0021A570(int32_t dispatch_index, const void *request_record);
extern void func_0022AA80(int32_t event_code, const void *event_record);
extern void func_002481B0(int32_t mode, const void *record);
extern void reset_character_shot_control_runtime(void);
extern void FUN_old_001B0B10(void);
extern void FUN_old_001B0810(void);

/* Target 0x0023A4B0, callback-table selector 7. The two five-word payloads
 * only have their final words initialized here; their other fields are
 * populated by the callees or consumed as opaque state. */
void run_character_action_callback_7(void)
{
    uint32_t dispatch_payload[12];
    uint32_t mode_payload[16];
    apply_collision_scene_action(-1, -1);
    func_00217620(-1, -1);
    func_00217390();
    dispatch_payload[4] = 0xffffffffU;
    func_0021A570(0x10, dispatch_payload);
    mode_payload[8] = 0xffffffffU;
    func_002481B0(7, mode_payload);
    reset_character_shot_control_runtime();
}

/* Target 0x0023A520, callback-table selector 6. The pair shape is supported
 * by the two pointer loads at offsets 0 and 4; the +0x1350 fields remain
 * opaque indices rather than named character-state fields. */
void emit_character_pair_index_event_0x12(
    CharacterActionPairCallbackArgument *argument);

/* Target 0x002367B0 (2004 release), callback-table selector 5. The record's six words are
 * retained as offsets until the source-level record contract is known. */
void initialize_character_action_callback_record(uint32_t *record);
