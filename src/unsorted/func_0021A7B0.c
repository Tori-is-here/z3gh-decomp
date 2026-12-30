#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern void *D_004279D4;

s32 func_0021A7B0(void) {
    M2C_FIELD(D_004279D4, s32 *, 0x180) = queue_file_read_by_id(0x1F8, 0, 1);
    return M2C_FIELD(D_004279D4, s32 *, 0x180);
}
