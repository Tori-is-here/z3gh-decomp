/* Behavior reconstruction of the per-frame scene effect render context. */
#include "scene_effect_context_update.h"

#include <stdint.h>
#include <string.h>

#include "gs_display_mode.h"
#include "audio_routes.h"
#include "fade_expiry.h"
#include "format_dispatch_registry.h"
#include "render_record_queue.h"
#include "render_node_graph.h"
#include "render_state_helpers.h"
#include "render_state_stack.h"
#include "resource_translation_context.h"
#include "scene_audio_route_defaults.h"
#include "scene_effect_render_node_setup.h"
#include "scene_runtime_mode_state.h"
#include "tcb_scheduler.h"

extern void apply_scene_effect_track_state(SceneEffectRenderContext *context);
extern int32_t FUN_old_0012D9F0(uint32_t audio_route_index);
extern uint32_t advance_pseudorandom_state(int32_t step_count);
extern void func_002C84A0(uint32_t scene_object, uint32_t selection);
void tick_scene_effect_selection_state(void *update_wrapper);
extern void set_audio_route_gain(float gain, int route_index);
extern void set_audio_route_state(int route_index, char state);
extern void func_00145200(float value, int32_t arg1, int32_t arg2);
extern void func_00145040(int32_t arg0, int32_t arg1,
                         int32_t notification, int32_t arg3);
extern void queue_zbuf_register_update(uint32_t context_selector,
                                       uint32_t update_mask);
extern void func_001F3620(int32_t fade_type, int32_t arg1);
extern void func_001F3600(int32_t duration, int32_t arg1);
extern void func_002BD7D0(uint64_t mask, uint32_t arg1);
extern void FUN_old_00229800(uint32_t track_record, void *output, int32_t index);
extern void func_002C8490(uint32_t scene_object, void *transform);
extern RenderRecordNode *FUN_old_0022D670(int32_t pool, uint32_t template_id);
extern RenderRecordNode *FUN_old_0022D860(int32_t pool, uint32_t template_id);
extern void begin_fade_decrement_with_callbacks(int32_t fade_mode,
                                                 void *completion,
                                                 void *per_frame);
extern void func_0012E250(int32_t route_index);
extern void release_file_request(void *request_owner, int32_t release_option);
extern void FUN_old_0022E0B0(uint32_t payload);
extern void dispatch_amb_resource_entries(void *resource_header);
extern void FUN_old_0022DB30(int32_t mode);
extern void func_002313B0(RenderRecordNode *node, int32_t state);
extern void func_002C84C0(uint32_t scene_object);
extern void release_pool_block(void *block);
extern void func_002BD700(void);
extern void *allocate_pool_block(uint32_t size, int allocation_class,
                                 const char *source_name, uint32_t source_tag);
extern void *queue_file_read_by_id(uint32_t file_id, void *destination,
                                   int work_option);
extern uint32_t func_002C8670(uint32_t template_id, uint32_t option,
                             uint32_t fallback);
extern void set_global_flag_001F35C0(void);
extern void func_002F2EC0(void);
extern void func_002BD930(void);
extern void func_003141A0(void);
extern void func_003155D0(void);
extern void func_00316AC0(void);
extern void func_003141D0(void);
extern void func_00315600(void);
extern void func_00316AF0(void);
extern void func_0031C640(void);
extern void func_003142D0(void);
extern void func_00315790(void);
extern void func_00316C60(void);
extern void func_00314360(void);
extern void func_00315820(void);
extern void func_00316CF0(void);
extern void FUN_old_002D20E0(void);
extern void FUN_old_002D1F20(SceneRuntimeModeTask *task);
extern uint32_t query_render_animation_mask(void *animation, float frame);
extern volatile uint32_t g_scene_effect_shared_record_004284F8;
/* Target bytes at 0x00470158 (2004 release) are keys 0x1095 and 0x1096. */
extern volatile uint64_t g_scene_audio_resource_key_pair_old_00470158;
extern volatile float g_scene_audio_route_gain_old_004E0618;

void tick_scene_effect_render_context(void *update_wrapper);

/* Target 0x002D0B60 (2004 release); the persistent callback omits the timer/fade tail. */
void tick_scene_effect_render_context_without_timer(void *update_wrapper);

/* Target 0x002D12B0 (2004 release); advances the timed scene transition into its state task. */
void tick_scene_effect_transition_context(void *update_wrapper);

/* Target 0x002D0C90 (2004 release); drives the selector and transition state machine. */
void tick_scene_effect_selection_state(void *update_wrapper);

/* Target 0x002D14C0 (2004 release); selects the next scene variant when its timer expires. */
void tick_scene_effect_variant_transition_context(void *update_wrapper);

/* Target 0x002D1770 (2004 release); waits for scene resources, then builds the first state. */
void tick_scene_effect_resource_wait_context(void *update_wrapper);

/* Target 0x002D9F10; retires the scene resource task and its node graph. */
typedef struct CleanupTask {
  uint32_t pad_00[3]; uint32_t *task_0c;
} CleanupTask;

typedef struct CleanupContext {
  void *track_owner;
  void *resource_header;
  uint32_t scene_object_08; RenderRecordNode *nodes[10]; void *extra_resource_34; RenderRecordNode *extra_node_38; uint32_t pad_3c[6]; int32_t audio_route_index_54;
} CleanupContext;

extern CleanupTask *D_004284F8;

void cleanup_scene_effect_resource_task(void)
{
    CleanupTask *record = D_004284F8;
    CleanupContext *context = (CleanupContext *)record->task_0c[0x30 / 4];
    if (context->audio_route_index_54 >= 0) {
        func_0012E250(context->audio_route_index_54);
    }
    if (record->task_0c != 0) {
        RenderRecordNode *nodes[11] = {0};
        int32_t index;
        nodes[0] = context->nodes[0];
        nodes[1] = context->nodes[1];
        nodes[2] = context->nodes[2];
        nodes[3] = context->nodes[3];
        nodes[4] = context->nodes[4];
        nodes[5] = context->nodes[5];
        nodes[6] = context->nodes[6];
        nodes[7] = context->nodes[7];
        nodes[8] = context->nodes[8];
        nodes[9] = context->nodes[9];
        nodes[10] = context->extra_node_38;
        for (index = 0; index < 11; ++index) {
            if (nodes[index] != 0) {
                func_002313B0(nodes[index], 1);
            }
        }

        func_002C84C0(context->scene_object_08);
        if (context->track_owner != 0) {
            release_pool_block(context->track_owner);
        }
        if (context->resource_header != 0) {
            release_pool_block(context->resource_header);
        }
        if (context->extra_resource_34 != 0) {
            release_pool_block(context->extra_resource_34);
        }
        release_pool_block(context);
        retire_tcb_record(record->task_0c);
    }
    release_pool_block(record);
    D_004284F8 = 0;
    func_002BD700();
}

/* Target 0x002DA090; registers the resource waiter and initializes its state. */
void begin_scene_effect_resource_sequence(uint8_t selected_slot);

/* Target 0x002DA160; queues the two files consumed by the scene waiter. */
void queue_scene_effect_resource_pair(void);

/* Target 0x002DA1F0; helper identities are unresolved. */
void run_scene_effect_runtime_cleanup_hooks(void);

/* Target 0x002D9F00; the task clears the shared record before tail-calling. */
void clear_scene_effect_record_and_run_cleanup_hooks(void);

/* Target 0x002DA220; meanings of the three dispatch modes are unresolved. */
void dispatch_scene_runtime_mode(void);

/* Target 0x002DA290; mode semantics and helper identities are unresolved. */
void prepare_then_dispatch_scene_runtime_mode(void);

/* Target 0x002DA300; the shared mode's meaning is unresolved. */
void dispatch_secondary_scene_runtime_mode(void);

/* Target 0x002D1DB0 (2004 release); helper and mode meanings remain provisional. */
void tick_scene_runtime_mode_state(SceneRuntimeModeTask *task);

/* Target 0x002DA4F0; the +0x4C mode remains semantically unnamed. */
void transition_scene_runtime_mode_back_to_tick(SceneRuntimeModeTask *task);

/* Target 0x002DA690; returns the shared scene runtime task's mode field. */
int32_t get_scene_runtime_mode(void);

/* Target 0x002DA930; clears the shared scene runtime task pointer. */
void clear_scene_runtime_mode_task(void);

/* Target 0x002DA940; advances selected modes and stores the selection value. */
void set_scene_runtime_mode_selection(int32_t selection);

/* Target 0x002DA9A0; releases the task's three request owners and retires it. */
void cleanup_scene_runtime_mode_task(void);

/* Target 0x002DA590; waits for all three requests before dispatching blocks. */
void finish_scene_runtime_mode_resource_loads(SceneRuntimeModeTask *task);

/* Target 0x002DAA00; registers the task and queues its three resource reads. */
void start_scene_runtime_mode_task(uint32_t priority,
                                   int32_t third_resource_variant,
                                   uint32_t translation_base);

/* Target 0x002DA6A0; mode, resource-record, and atlas semantics are partial. */
void update_scene_runtime_mode_rendering(void);
