#include "m2c_prelude.h"

typedef struct Loader {
    void *request;
    s32 unknown_04;
    void *task;
    s8 state;
} Loader;
extern Loader *D_004284A4;
extern char D_004261A0[], D_004261B0[];
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *queue_file_read_by_id(s32, void *, s32);
extern void *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void func_002AC290();
extern void func_002AC4B0();
static inline s8 loader_state(void)
{
    if ((s32)D_004284A4 == 0)
        return 0;
    return D_004284A4->state;
}
s32 func_002AC4F0(u8 *task)
{
    Loader *loader;

    D_004284A4 = allocate_pool_block(0x10, 0, D_004261A0, 0x1641);
    loader = D_004284A4;

    loader->request = queue_file_read_by_id(0x618, 0, 0);
    loader->task = register_tcb(func_002AC290, 0, 0xB000, 0x4000, 0, D_004261B0);
    loader->state = 1;
    *(void **)(task + 0x10) = func_002AC4B0;
    return loader_state() < 2 ? 3 : 1;
}
