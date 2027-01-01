#include "common.h"

typedef struct Setup {
    s32 a0;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 a4;
    s32 a5;
    s32 a6;
    s32 a7;
    void *buffer;
    s32 buffer_size;
    void *stack;
    s32 stack_size;
} Setup;

typedef struct Status {
    s32 status;
    void *function;
    void *stack;
    s32 stack_size;
    void *gp;
    s32 initial_priority;
    s32 priority;
    u8 pad_1C[0x14];
} Status;

extern const char *volatile D_003BC4A0;
extern s32 D_003BC4A4;
extern s32 D_003BC4A8;
extern Setup D_003BC4B0;
extern volatile s32 D_003BC548;
extern s32 D_003C3DD8;

void func_00157E18(void);
void func_00157EA0(void);
void func_00157FE8(void);
void func_00158010(void);
void func_00171DE8(void);
void func_00171AE0(void (*)(void), s32);
void func_00171AF8(void (*)(void), s32);
s32 GetThreadId(void);
s32 ReferThreadStatus(s32, Status *);
void func_001586B8(void);
void func_00158760(void *, s32);
void func_00158818(void);
void func_001588A0(void);
void func_00158928(void);
s32 func_001589C0(void *, s32);
s32 ChangeThreadPriority(s32, s32);
void func_00171A08(s32, void (*)(void), s32);

void func_00159750(Setup *arg0)
{
    Status status;
    D_003BC4A0;

    if (D_003BC4A4 == 0) {
        func_00171DE8();
        func_00171AE0(func_00157E18, 0);
        func_00171AF8(func_00157EA0, 0);
        if (arg0 == NULL) {
            D_003BC4B0.a5 = 24;
            D_003BC4B0.a0 = 1;
            D_003BC4B0.a1 = 8;
            D_003BC4B0.a2 = 15;
            D_003BC4B0.a3 = 16;
            D_003BC4B0.a4 = 18;
            D_003BC4B0.a6 = 25;
            D_003BC4B0.a7 = 26;
            D_003BC4B0.buffer = NULL;
            D_003BC4B0.buffer_size = 0;
            D_003BC4B0.stack = NULL;
            D_003BC4B0.stack_size = 0;
        } else {
            D_003BC4B0.a5 = arg0->a5;
            D_003BC4B0.a0 = arg0->a0;
            D_003BC4B0.a1 = arg0->a1;
            D_003BC4B0.a2 = arg0->a2;
            D_003BC4B0.a3 = arg0->a3;
            D_003BC4B0.a4 = arg0->a4;
            D_003BC4B0.a6 = arg0->a6;
            D_003BC4B0.a7 = arg0->a7;
            D_003BC4B0.buffer = arg0->buffer;
            D_003BC4B0.buffer_size = arg0->buffer_size;
            D_003BC4B0.stack = arg0->stack;
            D_003BC4B0.stack_size = arg0->stack_size;
        }
        D_003BC548 = GetThreadId();
        ReferThreadStatus(D_003BC548, &status);
        D_003C3DD8 = status.priority;
        func_001586B8();
        func_00158760(D_003BC4B0.buffer, D_003BC4B0.buffer_size);
        func_00158818();
        func_001588A0();
        func_00158928();
        func_001589C0(D_003BC4B0.stack, D_003BC4B0.stack_size);
        ChangeThreadPriority(D_003BC548, D_003BC4B0.a5);
        func_00171A08(6, func_00157FE8, 0);
        func_00171A08(7, func_00158010, 0);
        D_003BC4A8 = 1;
    }
    D_003BC4A4++;
}
