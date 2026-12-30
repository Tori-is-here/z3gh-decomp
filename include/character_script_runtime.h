#ifndef DBZ3_CHARACTER_SCRIPT_RUNTIME_H
#define DBZ3_CHARACTER_SCRIPT_RUNTIME_H

#include <stddef.h>
#include <stdint.h>

/* Observed fields in the character-action context reached through 0x00428160. */
typedef struct CharacterScriptRuntimeContext {
    uint8_t opaque_0000_07e1[0x07e2];
    int16_t script_input_mode_code_07e2; /* +0x07E2 */
    uint8_t opaque_07e4_07f9[0x16];
    int16_t condition_mode_07fa;       /* +0x07FA */
    int16_t selected_condition_value_07fc; /* +0x07FC */
    uint8_t opaque_07fe_8917[0x811a];
    int32_t character_count_8918;       /* +0x8918 */
    uint8_t opaque_891c_892b[0x10];
    uint32_t action_pause_gate;       /* +0x892c */
    float frame_delta;                /* +0x8930 */
    uint8_t opaque_8934_8937[0x04];
    int32_t runtime_mode_code_8938;   /* +0x8938 */
    uint8_t opaque_893c_8947[0x0c];
    float condition_threshold_8948;   /* +0x8948 */
    uint8_t opaque_894c_8973[0x28];
    void *state_by_controller[4];  /* +0x8974 */
    int16_t fade_transition_gate;     /* +0x8984 */
    uint8_t opaque_8986_8989[4];
    int16_t current_controller_index_898a;
    int16_t gate_word_898c;            /* +0x898c */
    volatile int16_t condition_mode_flag_898e; /* +0x898e */
    uint8_t opaque_8990_89b6[0x27];
    uint8_t unknown_byte_89b7;
    uint8_t opaque_89b8_89bb[0x04];
    uint8_t condition_event_pending_89bc; /* +0x89BC */
    uint8_t opaque_89bd_8ae7[0x12b];
    uint32_t unknown_runtime_flags_8ae8; /* +0x8AE8 */
    uint8_t opaque_8aec_8af0[0x05];
    uint8_t condition_auxiliary_flag_8af1; /* +0x8AF1 */
    uint8_t opaque_8af2_8af7[0x06];
    int8_t gate_byte_8af8;             /* +0x8af8 */
} CharacterScriptRuntimeContext;

typedef char CharacterScriptRuntimeContext_state_table_offset_check[
    (offsetof(CharacterScriptRuntimeContext, state_by_controller) == 0x8974)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_fade_gate_offset_check[
    (offsetof(CharacterScriptRuntimeContext, fade_transition_gate) == 0x8984)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_character_count_offset_check[
    (offsetof(CharacterScriptRuntimeContext, character_count_8918) == 0x8918)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_current_controller_offset_check[
    (offsetof(CharacterScriptRuntimeContext, current_controller_index_898a) == 0x898a)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_gate_word_offset_check[
    (offsetof(CharacterScriptRuntimeContext, gate_word_898c) == 0x898c)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_flag_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_mode_flag_898e) == 0x898e)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_gate_byte_offset_check[
    (offsetof(CharacterScriptRuntimeContext, gate_byte_8af8) == 0x8af8)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_unknown_flags_offset_check[
    (offsetof(CharacterScriptRuntimeContext, unknown_runtime_flags_8ae8) == 0x8ae8)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_mode_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_mode_07fa) == 0x07fa)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_script_input_mode_offset_check[
    (offsetof(CharacterScriptRuntimeContext, script_input_mode_code_07e2) == 0x07e2)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_value_offset_check[
    (offsetof(CharacterScriptRuntimeContext, selected_condition_value_07fc) == 0x07fc)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_runtime_mode_offset_check[
    (offsetof(CharacterScriptRuntimeContext, runtime_mode_code_8938) == 0x8938)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_threshold_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_threshold_8948) == 0x8948)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_pending_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_event_pending_89bc) == 0x89bc)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_auxiliary_flag_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_auxiliary_flag_8af1) == 0x8af1)
        ? 1 : -1];

/* The pointer word at ELF address 0x00428160. Keep it as a linker-resolved
 * symbol for functions whose target accesses it through $gp. */
extern CharacterScriptRuntimeContext *
    g_character_script_runtime_context_pointer_00428160;

#ifndef DBZ3_ADDR_CHARACTER_SCRIPT_RUNTIME_CONTEXT
#define DBZ3_ADDR_CHARACTER_SCRIPT_RUNTIME_CONTEXT 0x00428160u
#endif

#define g_character_script_runtime_context \
    (*(CharacterScriptRuntimeContext **)(uintptr_t) \
        DBZ3_ADDR_CHARACTER_SCRIPT_RUNTIME_CONTEXT)

#endif
