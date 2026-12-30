#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002C56A0();
extern void *D_0055EC60[];
extern void advance_hyper_control_scene_setup();

void func_00297DA0(void)
{
    s8 *new_var2;
    void *new_var;
    func_002C56A0(0xB000, 0x80000);
    new_var = D_0055EC60[0];
    new_var2 = (s8 *)new_var;
    *((TaskCallback *)(new_var2 + 0x1C)) = checked_callback(advance_hyper_control_scene_setup);
}
