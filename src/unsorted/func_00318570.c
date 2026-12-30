/* Same value and field types as the accepted 00144EC0 scheduler record.
 * EE stores the callback and work pointer as 32-bit words and invokes that
 * callback as void(tcb_record*). Keep those types at the source boundary.
 */
#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[0x10];
    u32 match_mask;
    u32 match_value;
    u32 priority;
    s32 frame_callback;
    s32 retire_callback;
    tcb_record *previous;
    tcb_record *next;
    u32 header_marker;
    u32 word_30;
    u32 word_34;
    u32 word_38;
    u32 word_3c;
    u8 payload[];
};

typedef void (*TcbStep)(tcb_record *);
typedef struct {
    s16 phase;
    u8 before_timer[0x1A];
    f32 remaining;
} SelectionPhase;

extern f32 D_0042803C;
extern void func_00317C80(u8 *);
extern void func_00316F30(u8 *);
extern void func_00318560(tcb_record *);

void func_00318570(tcb_record *task)
{
    SelectionPhase *work = (SelectionPhase *)task->word_30;
    f32 remaining;
    func_00317C80((u8 *)work);
    func_00316F30((u8 *)work);
    remaining = work->remaining - D_0042803C;
    work->remaining = remaining;
    if (remaining <= 0.0f) {
        work->phase = 7;
        task->frame_callback =
            (s32)(u32)(func_00318560 == 0 ? (TcbStep)0 : func_00318560);
    }
}
