#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct tcb_record tcb_record;
typedef void (*CameraTick)(tcb_record *);

void func_002A47A0(void *, s32, f32, f32, s32);
M2C_UNK func_002A4CE0();
s32 func_002A4EB0();
void configure_view_projection_state(void *, f32, f32);
M2C_UNK fill_default_view_projection_parameters();
extern f32 D_0042803C;
extern void func_002BD9D0(tcb_record *);

void func_002BE420(tcb_record *arg0)
{
    u8 *s0;
    f32 f3;
    f32 f0;
    f32 f0_2;
    f32 f0_3;
    f32 f3_2;
    f32 f3_3;
    u16 v1;
    s0 = *((void **)(((char *)arg0) + 0x30));
    f3 = *((f32 *)(s0 + 0xC0));
    if (f3 != 0.0f) {
        f0 = f3 - 0.125f * D_0042803C;
        *((f32 *)(s0 + 0xC0)) = f0;
        if (f0 < 0.0f) {
            *((f32 *)(s0 + 0xC0)) = 0.0f;
        }
    }
    v1 = *((u16 *)(s0 + 0xB0));
    if (v1 == 3) {
        *((f32 *)(s0 + 0xBC)) = 0.0f;
    } else if (v1 == 2) {
        f3_2 = *((f32 *)(s0 + 0xBC));
        if (f3_2 > 0.0f) {
            f0_2 = f3_2 - 2.0f * D_0042803C;
            *((f32 *)(s0 + 0xBC)) = f0_2;
            if (f0_2 < 0.0f) {
                *((f32 *)(s0 + 0xBC)) = 0.0f;
            }
        }
    } else if (v1 == 4) {
        f3_3 = *((f32 *)(s0 + 0xBC));
        if (f3_3 < 20.0f) {
            f0_3 = f3_3 + 2.0f * D_0042803C;
            *((f32 *)(s0 + 0xBC)) = f0_3;
            if (f0_3 > 20.0f) {
                *((f32 *)(s0 + 0xBC)) = 20.0f;
            }
        }
    }
    if (!func_002A4EB0(*((void **)s0))) {
        return;
    }
    func_002A4CE0(*((void **)s0));
    func_002A47A0(*((void **)s0), *((s16 *)(s0 + 0xB4)), 1.0f, 0.0f, 1);
    fill_default_view_projection_parameters(s0 + 0x50);
    configure_view_projection_state(s0 + 0x50, 0.0f, 0.0f);
    set_task_callback(arg0, func_002BD9D0);
}
