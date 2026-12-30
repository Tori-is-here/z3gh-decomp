#include "script_vm.h"

#include "audio_routes.h"
#include "callback_record_registry.h"
#include "effect_track_updates.h"

#include <string.h>

#define TARGET_WORD(address) (*(uint32_t *)(uintptr_t)(address))

extern void FUN_old_0013C580(uint32_t allocation_address);

/* Target entry 0x00218960 (2004 release): test the route index stored at record offset +8. */
uint32_t script_audio_route_state_probe(const uint32_t *record_fields);


extern uint32_t g_script_vm_action_word_00428328;

/* Target entry 0x0024C9C0 stores A0 to this word in its return delay slot. */
void store_global_word_0024C9C0(uint32_t value)
{
    g_script_vm_action_word_00428328 = value;
}

/* Target entry 0x002cf010 (2004 release): release optional resources through the context
 * pointer stored at callback argument +0x10. */
void cleanup_script_global_action_context(void *callback_context);


/* Target entry 0x002D74C0: create the named global action record used by
 * script opcode 0x85. The update callback's behavior remains open. */
void register_script_global_action(void);
