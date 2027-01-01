#include "common.h"

void ExitDeleteThread(void);
s32 WaitSema(s32);
void format_deci2_debug_output(const char *, ...);
extern s32 D_003A4790;
extern s32 D_003A4794;
extern s32 D_003A47A0;
extern volatile s32 D_003A47B4;
extern volatile s32 D_003A47E0;
extern volatile s32 D_003A47E4;
extern const char D_00415178[];
typedef void (*Callback)(s32);
extern Callback D_00430980;
extern void *D_00430984;
extern volatile s32 D_00430994;
typedef struct ThreadParam {
    s32 status;
    void *entry;
    void *stack;
    s32 stack_size;
    void *gp;
    s32 priority;
    s32 current_priority;
    s32 attribute;
    const char *option;
} ThreadParam;

extern ThreadParam D_00430998;
extern const char D_004151A0[];
s32 CreateThread(ThreadParam *);
void func_0010B3A0(s32, void *);
s32 ChangeThreadPriority(s32, s32);

static inline void *set_gp(void)
{
    void *old;

    __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(D_00430984));
    return old;
}

static inline void restore_gp(void *gp) { __asm__ volatile("move $28, %0" : : "r"(gp)); }

void func_00118150(void)
{
    while (1) {
        WaitSema(D_003A47A0);
        if (D_003A47E0 == -1) {
            D_003A47B4 = 0;
            D_003A47E0 = 0;
            D_003A4794 = 0;
            D_00430994 = 0;
            ExitDeleteThread();
        }
        if (D_003A4790 > 0)
            format_deci2_debug_output(D_00415178, D_00430980, D_003A47E4);
        if (D_00430980 != 0 && D_003A47E4 != 0) {
            void *gp = set_gp();
            D_00430980(D_003A47E4);
            restore_gp(gp);
        }
        D_003A47B4 = 0;
    }
}

s32 func_00118220(s32 priority, void *stack, s32 stack_size)
{
    s32 result = 1;
    if (D_003A4794 == 0) {
        D_00430998.stack_size = stack_size;
        D_00430998.entry = func_00118150;
        D_00430998.stack = stack;
        D_00430998.priority = priority;
        D_00430998.option = D_004151A0;
        D_00430998.gp = 0;
        D_003A4794 = CreateThread(&D_00430998);
        func_0010B3A0(D_003A4794, 0);
    } else {
        ChangeThreadPriority(D_003A4794, priority);
        result = 0;
    }
    return result;
}
