#include "m2c_prelude.h"

extern void func_002AF3E0(void);
extern f32 D_004284AC;
extern void *D_004284A8;
extern void retire_tcb_record(void *);
void func_002AF480(void)
{
    func_002AF3E0();
    D_004284AC -= 0.040000003f;
    if (D_004284AC < 0.0f) {
        D_004284AC = 0.0f;
        retire_tcb_record(D_004284A8);
        D_004284A8 = 0;
    }
}
