#include "m2c_prelude.h"

s16 claim_tcb_callback_slot();
void launch_script_thread_from_callback_slot();
void retire_tcb_records_by_masks();
void set_tcb_callback_slot_source();
void set_tcb_callback_slot_word_44();
void set_tcb_callback_slot_word_48();
void set_tcb_callback_slot_word_4c();
void set_tcb_callback_slot_word_50();
void set_tcb_callback_slot_word_54();
extern s32 D_00402F70[];
typedef struct { s32 pad[6]; s32 w18; s32 pad2[16]; } Tcb;
extern Tcb *D_00428154;
extern u8 *D_00428160;

void register_character_action_script_thread(s32 *arg0)
{
    u8 *p;
    s32 slot;
    u8 *a;
    p = D_00428160;
    if (p == 0) {
        return;
    }
    if (arg0 == 0) {
        retire_tcb_records_by_masks(1, 0x200030, 0);
        return;
    }
    if (*((s16 *)(p + 0x8984)) != 0) {
        return;
    }
    *((s16 *)(p + 0x8988)) = claim_tcb_callback_slot(0x5200, 1, 0x200010);
    slot = *((s16 *)(p + 0x8988));
    if (slot < 0) {
        return;
    }
    if (slot != *((s16 *)(p + 0x8986))) {
        D_00428154[slot].w18 = 0x200020;
    }
    a = (u8 *)arg0[0];
    *((u8 **)(p + 0x8974)) = a;
    *((s32 *)(p + 0x8978)) = arg0[1];
    *((s16 *)(p + 0x8984)) = 1;
    *((s16 *)(p + 0x898A)) = *((s32 *)(a + 0x1350));
    set_tcb_callback_slot_source(*((s16 *)(p + 0x8988)), arg0[2]);
    set_tcb_callback_slot_word_44(*((s16 *)(p + 0x8988)), D_00402F70);
    set_tcb_callback_slot_word_48(*((s16 *)(p + 0x8988)), arg0[4]);
    set_tcb_callback_slot_word_4c(*((s16 *)(p + 0x8988)), arg0[5]);
    set_tcb_callback_slot_word_50(*((s16 *)(p + 0x8988)), 0);
    set_tcb_callback_slot_word_54(*((s16 *)(p + 0x8988)), 0);
    launch_script_thread_from_callback_slot(*((s16 *)(p + 0x8988)), arg0[3]);
}
