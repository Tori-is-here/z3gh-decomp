#include "m2c_prelude.h"

typedef struct TaskRecord TaskRecord;
typedef void (*TaskCallback)(TaskRecord *);
extern TaskRecord *register_tcb(TaskCallback, TaskCallback, u32, u32, u32, const char *);
extern void set_global_flag_001F35C0(void);
extern void func_00312880(TaskRecord *);
extern TaskRecord **g_mode_reset_word_0042855C;
extern const char D_004274E8[];

void func_00312AC0(void)
{
    TaskRecord **slot;
    set_global_flag_001F35C0();
    slot = g_mode_reset_word_0042855C;
    *slot = register_tcb(func_00312880, 0, 0x3100, 0x4000, 2, D_004274E8);
}
