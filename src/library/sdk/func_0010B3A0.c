#include "common.h"

#define THREAD_DORMANT 16

typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stack_size;
    s32 rest[8];
} ThreadStatus;

s32 func_0010AD30(void);
s32 disable_interrupts(void);
s32 enable_interrupts(void);
s32 ReferThreadStatus(s32, ThreadStatus *);
s32 StartThread(s32, void *);

/* Starts a dormant thread, after clearing the registers saved at the end of its stack. */
s32 func_0010B3A0(s32 thread, void *argument)
{
    ThreadStatus info;
    s32 result;
    u8 *context;

    if (func_0010AD30() != 0) {
        return -1;
    }
    if (disable_interrupts() == 0) {
        return -1;
    }
    result = ReferThreadStatus(thread, &info);
    if (result < 0) {
        enable_interrupts();
        return result;
    }
    if (info.status != THREAD_DORMANT) {
        enable_interrupts();
        return -1;
    }
    context = info.stack + info.stack_size - 672;
    __asm__ volatile(
        "sq $0, 0(%0)\n\tsq $0, 16(%0)\n\tsq $0, 32(%0)\n\tsq $0, 48(%0)\n\t"
        "sq $0, 64(%0)\n\tsq $0, 80(%0)\n\tsq $0, 96(%0)\n\tsq $0, 112(%0)\n\t"
        "sq $0, 128(%0)\n\tsq $0, 144(%0)\n\tsq $0, 160(%0)\n\tsq $0, 176(%0)\n\t"
        "sq $0, 192(%0)\n\tsq $0, 208(%0)\n\tsq $0, 224(%0)\n\tsq $0, 240(%0)\n\t"
        "sq $0, 256(%0)\n\tsq $0, 272(%0)\n\tsq $0, 288(%0)\n\tsq $0, 304(%0)\n\t"
        "sq $0, 320(%0)\n\tsq $0, 336(%0)\n\tsq $0, 352(%0)\n\tsq $0, 368(%0)\n\t"
        "sq $0, 384(%0)\n\tsq $0, 400(%0)\n\tsq $0, 416(%0)\n\tsq $0, 432(%0)\n\t"
        "sq $0, 512(%0)\n\tsq $0, 528(%0)\n\tsq $0, 544(%0)\n\tsq $0, 560(%0)\n\t"
        "sq $0, 576(%0)\n\tsq $0, 592(%0)\n\tsq $0, 608(%0)\n\tsq $0, 624(%0)\n\t"
        "sll $8, %1, 0\n\tsd $8, 64(%0)\n\t"
        "lw $8, 448(%0)\n\tsd $8, 448(%0)\n\tsd $0, 456(%0)\n\t"
        "lw $8, 464(%0)\n\tsd $8, 464(%0)\n\tsd $0, 472(%0)\n\t"
        "lw $8, 480(%0)\n\tsd $8, 480(%0)\n\tsd $0, 488(%0)\n\t"
        "lw $8, 496(%0)\n\tsd $8, 496(%0)\n\tsd $0, 504(%0)"
        : : "r"(context), "r"(argument) : "$8", "memory");
    enable_interrupts();
    return StartThread(thread, argument);
}
