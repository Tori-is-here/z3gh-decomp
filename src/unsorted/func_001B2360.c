#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK FUN_old_001E9D10();
M2C_UNK func_001EA820();
M2C_UNK reset_character_audio_resource_requests();
M2C_UNK reset_character_audio_route_gains();
extern void func_001B2300();

void func_001B2360(void *arg0)
{
    reset_character_audio_resource_requests(1);
    reset_character_audio_route_gains(1);
    func_001EA820();
    M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(func_001B2300);
}
