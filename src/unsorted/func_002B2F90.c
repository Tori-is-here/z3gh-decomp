#include "m2c_prelude.h"

M2C_UNK cleanup_audio_routes();

s32 func_002B2F90(void *arg0, void *arg1) {
    cleanup_audio_routes(*M2C_FIELD(arg1, s32 **, 0x2C));
    return 1;
}
