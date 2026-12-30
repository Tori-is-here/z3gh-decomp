#include "m2c_prelude.h"

s32 get_scene_runtime_mode();

void func_002BA280(void *arg0)
{
    if (get_scene_runtime_mode() == 6) {
        s32 *q = (s32 *)(((u8 *)arg0) + 0x30);
        void *v = (void *)q[1];
        *((void **)(((u8 *)arg0) + 0x1C)) = (v == 0) ? (0) : (v);
        q[1] = 0;
    }
}
