#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

M2C_UNK func_0028A030();
M2C_UNK func_0028B5D0();
void func_0028B880(void *);

void func_0028C740(tcb_record *record) {
    u8 *arg0 = (u8 *)record;
    u8 *temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 **, 0x30);
    func_0028A030(temp_s0);
    func_0028B880(temp_s0);
    func_0028B5D0(temp_s0);
}
