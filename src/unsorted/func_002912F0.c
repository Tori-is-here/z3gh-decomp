#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    u8 unknown00[0x30];
    u8 values[6];
    u16 unknown36;
    u32 unknown38;
    u32 unknown3C;
    u8 unknown40[0x10];
    s32 unknown50;
} SaveBuffer;

extern void func_0028D780(s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_0028DFB0(s32);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memcpy(void *, const void *, u32);
extern void initialize_runtime_context(void *);
extern void func_001F2B90(SaveBuffer *, void *);
extern u32 advance_pseudorandom_state(s32);
extern void func_001F2650(SaveBuffer *, void *);
extern void func_001F2510(SaveBuffer *);
extern s32 func_0031F3C0(s32, s32, s32);
extern void func_002941C0(), func_002941B0(), func_00294200(), func_002928C0(), func_002911E0();
extern char D_00422FC8[];
extern u8 D_0046A5B0[];
extern u8 D_004283E0[8];
extern s32 D_004283EC, D_004283F4, D_004283F8, D_00428404, D_00428408;
extern SaveBuffer *D_00428410, *D_00428450;
extern void *D_0042843C, *D_0042844C;
extern TaskCallback D_00428444;
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586706[], D_00586652[], D_005866B2[], D_0058670A[], D_0058676A[];

static inline void play_sound(s32 route, s32 id)
{
    func_00145200(route, 0, D_004960D0[0]);
    if (D_004960D0[0] > 0.0f)
        func_00145040(route, 0, id, 0);
}

static inline void close_menu(void)
{
    D_004283F8 = 2;
    func_0028DFB0(-1);
    set_task_callback(D_0042843C, func_002941C0);
    D_00428444 = func_002941B0;
}

static inline void create_save(void)
{
    D_0042844C = allocate_pool_block(0x2BB30, 0, D_00422FC8, 0x97B);
    memcpy(D_0042844C, D_0046A5B0, 0x2BB30);
    initialize_runtime_context(D_0042844C);
    D_00428450 = allocate_pool_block(0xD6C0, 0, D_00422FC8, 0x980);
    func_001F2B90(D_00428450, D_0042844C);
    D_00428450->values[0] = D_004283E0[7];
    D_00428450->values[1] = D_004283E0[6];
    D_00428450->values[2] = D_004283E0[5];
    D_00428450->values[3] = D_004283E0[3];
    D_00428450->values[4] = D_004283E0[2];
    D_00428450->values[5] = D_004283E0[1];
    D_00428450->unknown36 = advance_pseudorandom_state(D_004283E0[1] & 0x1F);
    D_00428450->unknown38 = advance_pseudorandom_state(D_004283E0[2] & 0x1F);
    D_00428450->unknown3C = advance_pseudorandom_state(D_004283E0[5] & 0x1F);
    D_00428450->unknown50 = 0;
    func_001F2650(D_00428450, D_004283E0);
    func_001F2510(D_00428450);
    D_00428410 = D_00428450;
}

void func_002912F0(void *task)
{
    s32 pressed;
    s32 repeated;

    func_0028D780(D_004283F4);
    pressed = D_0058664E[0] | D_00586706[0];
    if (pressed & 0x1000) {
        play_sound(0, 5);
        close_menu();
        return;
    }
    if (pressed & 0x4000) {
        if (D_004283F4 != 0) {
            play_sound(0, 5);
            close_menu();
        } else {
            play_sound(0, 3);
            create_save();
            if (func_0031F3C0(D_004283EC, 0, 1) != 0) {
                func_0028DFB0(4);
                set_task_callback(task, func_00294200);
                D_004283F8 = 3;
                D_00428444 = func_002928C0;
                D_004283F4 = 1;
            } else {
                D_00428404 = 0;
                D_00428408 = 0;
                func_0028DFB0(0x20);
                set_task_callback(task, func_002911E0);
            }
        }
        return;
    }
    repeated = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
    switch (repeated & 0x50) {
    case 0x10:
    case 0x40:
        play_sound(0, 2);
        D_004283F4 ^= 1;
        return;
    }
}
