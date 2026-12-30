#include "m2c_prelude.h"
#include "mode_exit.h"

/* The dispatcher task has a void (*)(void *) member at byte offset 0x1C. */
typedef void (*ModeCallback)(void *);

extern void func_002A3580(void);
extern void func_001EEC40(void *task);
extern s32 g_fade_ready_004281EC;

void dispatch_mode_0x0c_followup(void *task)
{
    ModeCallback next;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        next = (func_001EEC40 == 0) ? (0) : (func_001EEC40);
        *((ModeCallback *)(((u8 *)task) + 0x1C)) = next;
        *D_0046A624 = 1;
        func_002A3580();
    }
}
