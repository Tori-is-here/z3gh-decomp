#include "background_render_tasks.h"

#include "tcb_scheduler.h"

#include <stdint.h>

extern void FUN_old_001F7F50(void);
extern void FUN_old_001F6140(void);
extern void FUN_old_001F62A0(void);
extern void FUN_old_001F7FA0(void);
extern void func_002D7DB0(void);
extern void func_0020BB50(uint32_t mask, uint32_t enabled);

extern uint32_t read_word(uint32_t address);


extern void write_word(uint32_t address, uint32_t value);


extern void retire_task_record(uint32_t global_address);


extern void register_task_record(uint32_t global_address,
                                 uint32_t callback,
                                 uint32_t priority,
                                 uint32_t match_value,
                                 uint32_t name_address);


/* Target 0x001FCDB0. */
void background_render_empty_hook(void);


/* Target 0x001F9E40 (2004 release). */
void retire_background_render_tasks(void);


/* Target 0x001FCF00. Callback names are strings at their original ELF addresses. */
void register_background_render_tasks(void);


/* Target 0x001FCDC0. */
void rebuild_background_render_tasks(void)
{
    retire_background_render_tasks();
    register_background_render_tasks();
}
