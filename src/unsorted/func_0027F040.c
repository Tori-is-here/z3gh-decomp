#include "m2c_prelude.h"

void memset_00125858();
void * register_tcb();
extern void *D_004283AC;
extern u8 D_00422B10[];
extern void func_0027EDB0();

void func_0027F040(void) {
    void *temp_v0;

    M2C_FIELD(D_004283AC, void **, 0x20) = register_tcb(&func_0027EDB0, 0, 0x3000, 0x200, 0x10, &D_00422B10);
    temp_v0 = M2C_FIELD(D_004283AC, void **, 0x20);
    memset_00125858((u8 *)temp_v0 + 0x30, 0, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x3C;
}
