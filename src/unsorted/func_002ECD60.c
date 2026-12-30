#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Work { u8 unknown_00[0xC]; s32 port; s32 slot; s32 file; s32 state; u8 unknown_1C[8]; s16 unknown_24; s16 unknown_26; u8 *data; s32 unknown_2C; } Work;
extern char D_00426D10[];
extern u8 D_0046A5B0[], D_0046A630[];
extern s8 D_0046A5D7[];
extern u8 D_004283E0[8];
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern void func_001F2B90(void *, void *);
extern void func_00119B48(void *);
extern void func_001F2650(void *, void *);
extern void func_001F2510(void *);
extern void func_001F3580(void);
extern void func_001F3590(void);
extern s32 func_002943F0(s32, s32, s32, void *, s32, s32, s32, void *, s32);
extern void func_002ED260();
extern void func_002ED320();
void func_002ECD60(u8 *task)
{
    Work *work = (Work *)(task + 0x30);

    work->data = allocate_pool_block(0xD6C0, 0, D_00426D10, 0x281);
    work->unknown_24 = 1;
    func_001F2B90(work->data, D_0046A5B0);
    func_00119B48(D_004283E0);
    func_001F2650(work->data, D_004283E0);
    func_001F2510(work->data);
    func_001F3580();
    if (func_002943F0(5, work->port, 0, work->data, work->slot, work->file, 0, D_0046A630, 0x2C) > 0) {
        set_task_callback(task, func_002ED260);
        work->state = 2;
    } else {
        release_pool_block(work->data);
        work->data = 0;
        work->state = 3;
        work->unknown_2C = 0;
        set_task_callback(task, func_002ED320);
        *D_0046A5D7 = work->unknown_26;
        func_001F3590();
    }
}
