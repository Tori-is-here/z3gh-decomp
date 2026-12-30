#include "m2c_prelude.h"

M2C_UNK func_00320990();
extern M2C_UNK D_00428170;

void clear_screen_vibration_controller(void *arg0) {
    s32 *index = (s32 *) ((u8 *) arg0 + 0x30);
    func_00320990(index[1]);
    *(&D_00428170 + *index) = 0;
}
