#include "m2c_prelude.h"
typedef u8 Tcb;
typedef void (*FrameCallback)(Tcb *);
void func_00283B30(u8 *);
void func_00283CF0(void *);
void func_0028D6D0(void);
void func_00282E40(s32);
extern void func_00284E40(Tcb *);
extern f32 D_0042803C;
static inline void set_next(Tcb *task, FrameCallback cb) {
    *(FrameCallback *)((u8 *)task + 0x1C) = cb == 0 ? 0 : cb;
}
void func_00284FB0(Tcb *task)
{
    u8 *state = *(u8 **)((u8 *)task + 0x38);
    f32 remaining;
    func_00283B30(state);
    remaining = *(f32 *)(state + 0x40) - D_0042803C;
    *(f32 *)(state + 0x40) = remaining;
    if (remaining <= 0.0f) {
        func_0028D6D0();
        func_00282E40(*(s32 *)(state + 0x00));
        func_00282E40(*(s32 *)(state + 0x04));
        func_00283CF0(state);
        *(f32 *)(state + 0x40) = 60.0f;
        set_next(task, func_00284E40);
    }
}
