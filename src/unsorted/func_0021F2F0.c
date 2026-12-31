#include "m2c_prelude.h"

typedef struct Scene {
    u8 unknown_0000[0x10E8];
    u8 *second_block;
    u8 unknown_10EC[4];
    s32 unknown_10F0;
    u8 unknown_10F4[4];
    s32 unknown_10F8;
    u8 unknown_10FC[0x10];
    u8 *first_block;
} Scene;
typedef struct Pool {
    u8 unknown_00[8];
    u8 **block;
} Pool;
extern Scene *D_00427A04;
extern Pool D_00421AA0[];
extern void release_pool_block(u8 *);
extern void func_00244160(void);

static inline void release(u8 **block)
{
    if (*block != 0) {
        release_pool_block(*block);
        *block = 0;
    }
}

void func_0021F2F0(void)
{
    Scene *scene;
    Pool *pool = (void *)D_00421AA0;
    scene = D_00427A04;

    if (*pool->block != 0) {
        release_pool_block(*pool->block);
        *pool->block = 0;
    }
    release(&scene->first_block);
    release(&scene->second_block);
    scene->unknown_10F0 = 0;
    scene->unknown_10F8 = 0;
    func_00244160();
}
