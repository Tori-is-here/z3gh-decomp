#include "m2c_prelude.h"
typedef struct Context { u8 *entry; s32 priority; u8 unknown_08[0x1C]; u8 *position; u8 *next; u8 *start; u8 unknown_30[0xC]; u8 *code; } Context;
typedef struct Thread Thread;
typedef s32 (*Opcode)(Thread *, Context *, u8 **);
typedef s32 (*Command)(Thread *, Context *);
typedef struct Slot { u8 unknown_00[0xC]; s32 state; u8 unknown_10[4]; s32 mask; s32 value; u8 unknown_1C[0x24]; s32 offset; Command **commands; u8 unknown_48[8]; void (*on_restart)(Thread *, Context *); } Slot;
struct Thread { Slot *slot; Context *context; s16 wait; s16 unknown_0A; void (*on_enter)(Thread *, Context *); s32 (*on_run)(Thread *, Context *); void (*on_leave)(Thread *, Context *); };
typedef struct Task { u8 unknown_00[0x30]; Thread thread; } Task;
extern Opcode *D_003B72D0[];
extern void retire_tcb_record(Task *);
extern void retire_tcb_records_by_masks(s32, s32, s32);
extern Task *create_script_vm_thread(Slot *, u8 *, u32);
static inline void retire_threads(Thread *thread)
{
    s32 mask = thread->slot->mask;
    s32 value = thread->slot->value;

    retire_tcb_records_by_masks(mask, value, 1);
}
static inline Task *restart_thread(Thread *thread, Context *context)
{
    Slot *slot = thread->slot;
    u8 *entry = context->entry;
    s32 priority = context->priority;

    return create_script_vm_thread(slot, entry, priority);
}
void run_script_vm_thread(Task *task)
{
    Thread *thread = &task->thread;
    Context *context = task->thread.context;
    u8 *position = context->position;
    s32 result;
    Command command;

    if (task->thread.on_enter != 0)
    {
        void (*callback)(Thread *, Context *) = thread->on_enter;

        callback(thread, context);
    }
    if (thread->on_run != 0) {
        s32 (*callback)(Thread *, Context *) = thread->on_run;

        result = callback(thread, context);
        if ((result & 0xFF) != 1)
            goto handle;
    }
    if (thread->slot->state == 3)
        goto leave;
    result = thread->wait;
    if (result > 0) {
        result--;
        thread->wait = result;
        goto leave;
    }
run:
    do {
        Opcode run;

        result = *position;
        position++;
        run = D_003B72D0[result >> 4][result & 0xF];
        result = run(thread, context, &position);
    } while (result == 1);
handle:
    switch (result & 0xFF) {
    case 2:
        thread->wait = result >> 8;
        context->start = context->code + thread->slot->offset;
        context->position = context->next;
        break;
    case 3:
        thread->wait = result >> 8;
        context->position = position;
        break;
    case 4:
        retire_tcb_record(task);
        break;
    case 5: {
        Task *next;
        void (*callback)(Thread *, Context *);

        thread->slot->state = 4;
        retire_threads(thread);
        thread->slot->state = 2;
        next = restart_thread(thread, context);
        callback = thread->slot->on_restart;
        if (callback != 0)
            callback(&next->thread, context);
        return;
    }
    case 6:
        retire_threads(thread);
        break;
    case 7:
        context->position = position;
        command = thread->slot->commands[(result >> 12) & 0xFFF][(result >> 8) & 0xF];
        result = command(thread, context);
        if (result == 1)
            goto run;
        goto handle;
    case 8:
        return;
    case 0:
    case 1:
    default:
        break;
    }
leave:
    if (thread->on_leave != 0)
    {
        void (*callback)(Thread *, Context *) = thread->on_leave;

        callback(thread, context);
    }
}
