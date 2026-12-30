#include <stdint.h>

#include "game_mode_runtime_init.h"
#include "scene_effect_context_update.h"
#include "tcb_scheduler.h"

extern void FUN_old_001EB250(void *task_context);
extern void FUN_old_001EB760(void *task_context);
extern void FUN_old_001ECEA0(void *task_context);
extern void FUN_old_001EE920(void *task_context);
extern void FUN_old_001EB9A0(void *task_context);
extern void FUN_old_001EBB90(void *task_context);
extern void FUN_old_001EC250(void *task_context);
extern void FUN_old_001EC9E0(void *task_context);
extern void FUN_old_001EE150(void *task_context);
extern void FUN_old_001EB070(void *task_context);
extern void FUN_old_001EBE50(void *task_context);
extern void FUN_old_001EC0A0(void *task_context);
extern void FUN_old_001EC840(void *task_context);
extern void FUN_old_001ECD10(void *task_context);
extern void FUN_old_001EDD00(void *task_context);
extern void FUN_old_001EDF90(void *task_context);
extern void FUN_old_001EEAF0(void *task_context);
extern void FUN_old_001EECD0(void *task_context);
extern void FUN_old_001B0EC0(void);
extern void FUN_old_002D1980(void);
extern void FUN_old_0026E3B0(void);
extern void FUN_old_002E0E50(void);
extern void FUN_old_002B96F0(void);
extern void FUN_old_002C3E40(void);
extern void FUN_old_00269730(void);
extern void FUN_old_0029CCC0(void);
extern void FUN_old_00264E30(void);
extern void FUN_old_001EAF90(void *task_context);
extern void FUN_old_001EBD90(void *task_context);
extern void FUN_old_001EBFE0(void *task_context);
extern void FUN_old_001EC770(void *task_context);
extern void FUN_old_001ECC50(void *task_context);
extern void FUN_old_001EDC00(void *task_context);
extern void FUN_old_001EDED0(void *task_context);
extern void FUN_old_001EEA90(void *task_context);
extern void FUN_old_001EEC70(void *task_context);
extern void FUN_old_001EAE70(void *task_context);
extern void FUN_old_001EBCA0(void *task_context);
extern void FUN_old_001EBEF0(void *task_context);
extern void FUN_old_001EC680(void *task_context);
extern void FUN_old_001ECB60(void *task_context);
extern void FUN_old_001EDAC0(void *task_context);
extern void FUN_old_001EDDE0(void *task_context);
extern void FUN_old_001EC5E0(void *task_context);
extern void FUN_old_001ED150(void *task_context);
extern void FUN_old_001ED300(void *task_context);
extern void FUN_old_001ED9E0(void *task_context);
extern void FUN_old_00307430(void);
extern void FUN_old_00304E70(void);
extern void FUN_old_00298EA0(void);
extern void FUN_old_002EC620(void);
extern void FUN_old_001EC520(void *task_context);
extern void FUN_old_001ED0C0(void *task_context);
extern void FUN_old_001ED270(void *task_context);
extern void FUN_old_001ED880(void *task_context);
extern void func_002F6FF0(void);
extern void FUN_old_002ECB10(void);
extern void FUN_old_001EC430(void *task_context);
extern void FUN_old_001ED020(void *task_context);
extern void FUN_old_001ED1D0(void *task_context);
extern void FUN_old_001ED740(void *task_context);
extern void FUN_old_001ED6A0(void *task_context);
extern void FUN_old_001ED4C0(void *task_context);
extern void FUN_old_001ED600(void *task_context);
extern void FUN_old_001ED430(void *task_context);
extern void FUN_old_0030F0E0(void);
extern void FUN_old_003070A0(void);
extern void FUN_old_0012D900(int32_t route_index);
extern int call_sif_rpc_operation_0x21(uint32_t input_word);
extern int call_sif_rpc_operation_0x14(uint32_t input_word);
extern void begin_fade_decrement_with_callbacks(
    int32_t fade_mode, void (*completion_callback)(void),
    void (*per_frame_callback)(float value));
extern void FUN_old_003107E0(int16_t value);
extern void func_0031B190(void);
extern void func_00312AC0(void);
extern void func_002B03A0(void);
extern void func_001F3610(void);
extern void FUN_old_00310900(void);
extern void func_0031B1D0(void);
extern void FUN_old_003071C0(void);
extern void func_0029F360(void);
extern void func_002A35C0(void);
extern void func_002C1460(void);
extern void func_0026B270(void);
extern void FUN_old_001B13F0(int32_t value);
extern void func_0026D1F0(void);
extern void FUN_old_002D1D40(void);
extern void FUN_old_002D1CC0(void);
extern void func_00145200(float value, int32_t argument_1, int32_t argument_2);
extern void func_00145040(uint32_t argument_0, uint32_t argument_1,
                         uint32_t argument_2, uint32_t argument_3);
extern void begin_fade_increment_with_callbacks(
    int32_t fade_mode, void (*completion_callback)(void),
    void (*per_frame_callback)(float value));
extern void func_001B30D0(uint32_t first, uint32_t second);
extern void func_001B3090(void);
extern void FUN_old_002D1AE0(int8_t mode_parameter);
extern void FUN_old_00269820(int16_t mode_parameter, int32_t zero);
extern void FUN_old_00264EE0(int16_t mode_parameter);
extern void func_002724F0(void);
extern void func_002EAD10(void);
extern void func_002C1390(int16_t mode_parameter, int32_t zero);
extern void FUN_old_002C4010(void);
extern void func_002A3580(void);
extern void queue_scene_effect_resource_pair(void);
extern void func_0026D1F0(void);
extern void FUN_old_00264FB0(void);
extern void FUN_old_0026E4A0(void);
extern void FUN_old_002E18D0(void);
extern void func_002C1460(void);
extern void FUN_old_002C4140(void);
extern void func_002A35C0(void);
extern void FUN_old_003074C0(void);
extern void FUN_old_001B13F0(int32_t value);
extern void FUN_old_00304FB0(uint32_t value);
extern void FUN_old_001EA480(void);
extern void FUN_old_002E2210(void);
extern void func_0029F360(void);
extern void func_002F6C50(void);
extern void func_0026B270(void);
extern void FUN_old_00267C40(int8_t first, int8_t second);
extern void func_00312DB0(void);
extern void func_002EB9A0(void);
extern void func_003107B0(void);
extern void func_0029F320(void);
extern void FUN_old_002ECAC0(void);
extern void func_002F23A0(void);
extern void func_002EB9A0(void);
extern void FUN_old_002E2210(void);
extern void func_002F43D0(void);
extern void func_002F2410(void);
extern void func_002F2480(void);
extern void func_002F6B90(uint32_t value);

/* 0x001EAC20 (2004 release): advance the reset/mode handoff and install the next task callback. */
void advance_game_mode_transition_callback(void *task_context);


/* 0x001EAD10 (2004 release): install the handoff callback, then initialize or dispatch a mode. */
void run_game_mode_transition_callback(void *task_context);


/* 0x001EADD0 (2004 release): install the preceding callback and dispatch secondary scene mode. */
void dispatch_game_mode_transition_callback(void *task_context);


/* 0x0031C840 is a return instruction followed by a nop. */
void empty_game_mode_transition_hook(void)
{
}

/* 0x001EB5B0 (2004 release): transition out of active mode 0x18. */
void dispatch_scene_mode_0x18_transition_callback(void *task_context);


/* 0x001EE6D0 (2004 release): transition out of active mode 5 to another game mode. */
void dispatch_game_mode_5_transition_callback(void *task_context);


/* 0x001EB4E0 (2004 release): continue the scene-mode handoff and start selected subsystems. */
void dispatch_scene_mode_0x18_followup_callback(void *task_context);


/* 0x001EE530 (2004 release): continue the mode-5 handoff through its mode-specific helpers. */
void dispatch_game_mode_5_followup_callback(void *task_context);


/* 0x001EB3F0 (2004 release): consume the mode request and continue the scene-mode handoff. */
void advance_scene_mode_runtime_handoff(void *task_context);


/* 0x001EE320 (2004 release): consume a mode request, update submode state, and continue. */
void advance_game_mode_runtime_handoff(void *task_context);


/* 0x001EB330 (2004 release): process the next mode after entering mode 0x19. */
void handle_mode_0x19_transition(void *task_context);


/* 0x001EB830 (2004 release): process the next mode after entering mode 0x17. */
void handle_mode_0x17_transition(void *task_context);


/* 0x001ECF70 (2004 release): transition out of the mode-0x0e route. */
void handle_mode_0x0e_transition(void *task_context);


/* 0x001EE9E0 (2004 release): transition out of mode 4. */
void handle_mode_0x04_transition(void *task_context);


/* 0x001EBA50 (2004 release): transition out of mode 0x16. */
void handle_mode_0x16_transition(void *task_context);


/* 0x001EBC20 (2004 release): transition out of mode 0x1c. */
void handle_mode_0x1c_transition(void *task_context);


/* 0x001EC340 (2004 release): transition out of mode 0x13. */
void handle_mode_0x13_transition(void *task_context);


/* 0x001ECAB0 (2004 release): transition out of mode 0x10. */
void handle_mode_0x10_transition(void *task_context);


/* 0x001EE250 (2004 release): transition out of mode 6. */
void handle_mode_0x06_transition(void *task_context);


/* 0x001EB250 (2004 release): continue the mode-0x19 route after the reset handshake. */
void dispatch_mode_0x19_followup(void *task_context);


/* 0x001EB760 (2004 release): continue the mode-0x17 route after the reset handshake. */
void dispatch_mode_0x17_followup(void *task_context);


/* 0x001ECEA0 (2004 release): continue the mode-0x0e route after the reset handshake. */
void dispatch_mode_0x0e_followup(void *task_context);


/* 0x001EE920 (2004 release): continue the mode-4 route after the reset handshake. */
void dispatch_mode_0x04_followup(void *task_context);


/* 0x001EB9A0 (2004 release): continue the mode-0x16 route after the reset handshake. */
void dispatch_mode_0x16_followup(void *task_context);


/* 0x001EBB90 (2004 release): continue the mode-0x1c route after the reset handshake. */
void dispatch_mode_0x1c_followup(void *task_context);


/* 0x001EC250 (2004 release): continue the mode-0x13 route after the reset handshake. */
void dispatch_mode_0x13_followup(void *task_context);


/* 0x001EC9E0 (2004 release): continue the mode-0x10 route after the reset handshake. */
void dispatch_mode_0x10_followup(void *task_context);


/* 0x001EE150 (2004 release): continue the mode-6 route after the reset handshake. */
void dispatch_mode_0x06_followup(void *task_context);


/* 0x001EB130 (2004 release): consume a request and hand off mode 0x1A/5/0x18. */
void advance_mode_0x1a_handoff(void *task_context);


/* 0x001EB670 (2004 release): consume a request and hand off mode 5 or 0x18. */
void advance_mode_0x17_handoff(void *task_context);


/* 0x001EB8E0 (2004 release): consume a request and hand off mode 5. */
void advance_mode_0x16_handoff(void *task_context);


/* 0x001EBAF0 (2004 release): mode-0x1C callback; this target stores the exchanged words in a different order. */
void advance_mode_0x1c_handoff(void *task_context);


/* 0x001EC140 (2004 release): consume a request and select mode 0x15/0x14/5 callbacks. */
void advance_mode_0x13_handoff(void *task_context);


/* 0x001EC8F0 (2004 release): consume a request and select mode 0x11/5 callbacks. */
void advance_mode_0x10_handoff(void *task_context);


/* 0x001ECDB0 (2004 release): consume a request and select mode 0x0F/5 callbacks. */
void advance_mode_0x0e_handoff(void *task_context);


/* 0x001EE040 (2004 release): consume a request and select mode 8/7/5 callbacks. */
void advance_mode_0x06_handoff(void *task_context);


/* 0x001EE820 (2004 release): consume a request and set the mode-3/2 input word. */
void advance_mode_0x04_handoff(void *task_context);


/* 0x001EB070 (2004 release): follow the mode-0x1A request into mode 0x1B or 0x18. */
void follow_mode_0x1a_request(void *task_context);


/* 0x001EBE50 (2004 release): follow mode 0x15 into mode 0x13. */
void follow_mode_0x15_request(void *task_context);


/* 0x001EC0A0 (2004 release): follow mode 0x14 into mode 0x13. */
void follow_mode_0x14_request(void *task_context);


/* 0x001EC840 (2004 release): follow mode 0x11 into mode 0x12 or mode 5. */
void follow_mode_0x11_request(void *task_context);


/* 0x001ECD10 (2004 release): follow mode 0x0F into mode 0x0E. */
void follow_mode_0x0f_request(void *task_context);


/* 0x001EDD00 (2004 release): follow mode 8 into the next mode-specific request. */
void follow_mode_0x08_request(void *task_context);


/* 0x001EDF90 (2004 release): follow mode 7 into mode 8 or mode 6. */
void follow_mode_0x07_request(void *task_context);


/* 0x001EEAF0 (2004 release): tick the mode-3 countdown and begin its fade transition. */
void tick_mode_0x03_fade(void *task_context);


/* 0x001EECD0 (2004 release): continue the mode-2 request while it remains pending. */
void follow_mode_0x02_request(void *task_context);


/* 0x001EAF90 (2004 release): dispatch the mode-0x1A request after the reset gate opens. */
void dispatch_mode_0x1a_followup(void *task_context);


/* 0x001EBD90 (2004 release): dispatch mode 0x15's mode-0x13 or mode-5 request. */
void dispatch_mode_0x15_followup(void *task_context);


/* 0x001EBFE0 (2004 release): dispatch mode 0x14's mode-0x13 or mode-5 request. */
void dispatch_mode_0x14_followup(void *task_context);


/* 0x001EC770 (2004 release): dispatch mode 0x11's mode-0x12 or mode-5 request. */
void dispatch_mode_0x11_followup(void *task_context);


/* 0x001ECC50 (2004 release): dispatch mode 0x0F's mode-0x0E or mode-5 request. */
void dispatch_mode_0x0f_followup(void *task_context);


/* 0x001EDC00 (2004 release): dispatch the mode-8 request through its four observed routes. */
void dispatch_mode_0x08_followup(void *task_context);


/* 0x001EDED0 (2004 release): dispatch mode 7's mode-8 or mode-6 request. */
void dispatch_mode_0x07_followup(void *task_context);


/* 0x001EEA90 (2004 release): complete the mode-3 fade when a reset request is pending. */
void finish_mode_0x03_fade(void *task_context);


/* 0x001EEC70 (2004 release): complete the mode-2 fade when a reset request is pending. */
void finish_mode_0x02_fade(void *task_context);


/* 0x001EAE70 (2004 release): consume the mode-0x1A request and install its next callback. */
void advance_mode_0x1a_branch_handoff(void *task_context);


/* 0x001EBCA0 (2004 release): consume the mode-0x15 branch and continue mode 0x13. */
void advance_mode_0x13_from_mode_0x15_handoff(void *task_context);


/* 0x001EBEF0 (2004 release): consume the mode-0x14 branch and continue mode 0x13. */
void advance_mode_0x13_from_mode_0x14_handoff(void *task_context);


/* 0x001EC680 (2004 release): consume the mode-0x11 branch and route mode 0x12. */
void advance_mode_0x12_handoff(void *task_context);


/* 0x001ECB60 (2004 release): consume the mode-0x0F branch and continue mode 0x0E. */
void advance_mode_0x0e_from_mode_0x0f_handoff(void *task_context);


/* 0x001EDAC0 (2004 release): consume the mode-8 branch and select its mode-specific callback. */
void advance_mode_0x0c_group_handoff(void *task_context);


/* 0x001EDDE0 (2004 release): consume the mode-7 branch and continue mode 8 or mode 6. */
void advance_mode_0x08_group_handoff(void *task_context);


/* 0x001EC5E0 (2004 release): follow a mode-0x12 request into mode 0x11. */
void follow_mode_0x12_request(void *task_context);


/* 0x001ED150 (2004 release): follow a mode-0x0C request and continue mode 6 cleanup. */
void follow_mode_0x0c_request(void *task_context);


/* 0x001ED300 (2004 release): follow a mode-0x0B request and continue mode 0x0C setup. */
void follow_mode_0x0b_request(void *task_context);


/* 0x001ED9E0 (2004 release): follow a mode-9 request through modes 10/8/6. */
void follow_mode_0x09_request(void *task_context);


/* 0x001EC520 (2004 release): dispatch the mode-0x12 request into mode 0x11. */
void dispatch_mode_0x12_followup(void *task_context);


/* 0x001ED0C0 (2004 release): dispatch the mode-0x0C request into mode 6 cleanup. */
void dispatch_mode_0x0c_followup(void *task_context);


/* 0x001ED270 (2004 release): dispatch the mode-0x0B request into mode-0x0C setup. */
void dispatch_mode_0x0b_followup(void *task_context);


/* 0x001ED880 (2004 release): dispatch story-mode requests, including the STORY OVER path. */
void dispatch_mode_0x09_followup(void *task_context);


/* 0x001EC430 (2004 release): consume mode 0x11 state and continue its transition route. */
void advance_mode_0x11_handoff(void *task_context);


/* 0x001ED020 (2004 release): exchange mode request words for the mode-6 cleanup route. */
void advance_mode_0x06_cleanup_handoff(void *task_context);


/* 0x001ED1D0 (2004 release): exchange request words and continue the mode-0x0B route. */
void advance_mode_0x0b_handoff(void *task_context);


/* 0x001ED740 (2004 release): consume story-mode request words and install the next phase. */
void advance_story_mode_handoff(void *task_context);


/* 0x001ED6A0 (2004 release): follow the mode-10 branch into its mode-8 request. */
void follow_mode_0x0a_request(void *task_context);


/* 0x001ED4C0 (2004 release): follow the mode-0x0D branch through mode-6 cleanup. */
void follow_mode_0x0d_request(void *task_context);


/* 0x001ED600 (2004 release): dispatch the mode-0x0A branch into mode 8. */
void dispatch_mode_0x08_from_mode_0x0a_followup(void *task_context);


/* 0x001ED430 (2004 release): dispatch the mode-0x0D branch into mode-6 cleanup. */
void dispatch_mode_0x06_from_mode_0x0d_followup(void *task_context);


/* 0x001ED380 (2004 release): consume the pending mode request and retire its temporary TCB. */
void finish_mode_0x06_request(void *task_context);


/* 0x001ED540 (2004 release): finish the mode-8 request, then dispatch its common transition. */
void finish_mode_0x08_request(void *task_context);


/* 0x001EED50 (2004 release): exchange the mode request and continue through 0x002F23A0. */
void finish_game_mode_dispatch_after_old_002E8400(void *task_context);


/* 0x001EEDF0 (2004 release): advance the request through 0x002EB9A0. */
void continue_game_mode_dispatch_after_old_002E21C0(void *task_context);


/* 0x001EEE70 (2004 release): advance a non-sentinel request through 0x002E2210 (2004 release). */
void continue_game_mode_dispatch_after_old_002E2210(void *task_context);


/* 0x001EEEF0 (2004 release): exchange the mode request and dispatch through 0x002F43D0. */
void finish_game_mode_dispatch_after_old_002EA080(void *task_context);


/* 0x001EEF90 (2004 release): advance the request through 0x002F2410. */
void continue_game_mode_dispatch_after_old_002E8470(void *task_context);


/* 0x001EF010 (2004 release): advance a non-sentinel request through 0x002F2480. */
void continue_game_mode_dispatch_after_old_002E84E0(void *task_context);
