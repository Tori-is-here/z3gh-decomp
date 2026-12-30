#include "m2c_prelude.h"

s32 start_audio_file_name_on_route();
extern void func_002B31E0();

s32 func_002B3240(void *arg0, void *arg1) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg1, void **, 0x2C);
    M2C_FIELD(arg1, s32 *, 0) = start_audio_file_name_on_route(M2C_FIELD(temp_a0, s32 *, 4), M2C_FIELD(arg1, s32 *, 0x20) + M2C_FIELD(temp_a0, s32 *, 0), 0);
    M2C_FIELD(arg0, void **, 0x10) = (void *)&func_002B31E0;
    return 3;
}
