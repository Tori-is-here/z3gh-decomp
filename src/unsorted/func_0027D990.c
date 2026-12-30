#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_0027BF80();
s32 get_scene_runtime_mode();
extern M2C_UNK func_0027E1C0[];
extern u8 *D_004283AC;

void func_0027D990(u8 *arg0)
{
    M2C_FIELD(D_004283AC, s32 *, 0xA0) = M2C_FIELD(D_004283AC, s32 *, 0xA0) + 1;
    M2C_FIELD(D_004283AC, s32 *, 0x100) = M2C_FIELD(D_004283AC, s32 *, 0x100) + 1;
    M2C_FIELD(D_004283AC, s32 *, 0x130) = M2C_FIELD(D_004283AC, s32 *, 0x130) + 1;
    M2C_FIELD(D_004283AC, s32 *, 0x190) = M2C_FIELD(D_004283AC, s32 *, 0x190) + 1;
    M2C_FIELD(D_004283AC, s32 *, 0xD0) = M2C_FIELD(D_004283AC, s32 *, 0xD0) + 1;
    func_0027BF80();
    if (get_scene_runtime_mode() == 6) {
        set_task_callback(arg0, (TaskCallback)func_0027E1C0);
    }
}
