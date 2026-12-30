#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    s8 selected;
    s8 bytes[7];
    u32 ticks;
} SectionInfo;

typedef struct MenuState MenuState;
typedef struct MenuTask MenuTask;
typedef void (*MenuStep)(MenuTask *);
typedef struct ChoiceTask ChoiceTask;
struct MenuState {
    u8 pad0[8];
    ChoiceTask *choice;
    u8 pad0C[10];
    s8 bytes[7];
    s8 selected;
    u8 pad1E[10];
    u32 ticks;
    u32 remaining;
};

struct MenuTask {
    u8 pad0[0x1C];
    MenuStep step;
    u8 pad20[16];
    MenuState *state;
};

void func_00313190(MenuState *);
s32 func_00282B30(ChoiceTask *, SectionInfo *);
s16 func_00282B20(ChoiceTask *);
s8 func_00282AF0(ChoiceTask *);
s8 func_00282AE0(ChoiceTask *);
void func_00282B60(ChoiceTask *);
void func_00282E40(ChoiceTask *);
void func_002FABB0(void);
void func_001F3620(s32, s32);
void func_001F3600(s32, s32);
void func_00313B40(MenuTask *);
void func_00313A90(MenuTask *);
extern const u32 *D_0040E980[];
extern u16 D_00578816[];
extern s8 D_0046A5D6[];
extern u16 D_0058664E[];

extern void func_00145200(s32, s32, f32);
extern void func_00145040();
extern f32 D_004960D0[];
void func_00313B50(MenuTask *task)
{
    MenuState *state;
    SectionInfo info;
    state = task->state;
    func_00313190(state);
    if (func_00282B30(state->choice, &info)) {
        long section = func_00282B20(state->choice);
        const s8 *digits = info.bytes;
        u32 idx;
        u32 ticks;
        u32 value;
        u32 remaining;
        state->bytes[0] = digits[0];
        state->bytes[1] = digits[1];
        state->bytes[2] = digits[2];
        state->bytes[3] = digits[3];
        state->bytes[4] = digits[4];
        state->bytes[5] = digits[5];
        state->bytes[6] = digits[6];
        state->selected = info.selected;
        state->ticks = info.ticks;
        ticks = state->ticks;
        idx = (u8)state->selected;
        if (((s8)section) == 0x26) {
            remaining = 0;
        } else {
            value = D_0040E980[(s8)section][(u8)idx];
            remaining = (value == 0) ? (0) : (value - ticks);
        }
        state->remaining = remaining;
        D_00578816[0] = section;
    }
    if (func_00282AF0(state->choice) == 4) {
        u16 flags = D_0058664E[D_0046A5D6[0] * 0x5C];
        if (flags & 0x1000) {
            MenuStep step;
            func_00145200(0, 0, *D_004960D0);
            if (!(*D_004960D0 <= 0.0f)) {
                func_00145040(0, 0, 5, 0);
            }
            func_00282B60(state->choice);
            func_001F3620(0x17, 0);
            func_001F3600(0xA, 0);
            step = (func_00313B40 == 0) ? (0) : (func_00313B40);
            task->step = step;
            return;
        }
    }
    if (func_00282AE0(state->choice) == 1) {
        MenuStep step;
        func_002FABB0();
        func_00282E40(state->choice);
        set_task_callback(task, func_00313A90);
    }
}
