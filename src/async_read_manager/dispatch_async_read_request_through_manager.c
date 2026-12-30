#include "m2c_prelude.h"
#include "vu_inline.h"
u8 *func_00217720();
M2C_UNK memcpy_001256A0();
u8 *register_tcb();
extern M2C_UNK D_004279E0;
extern u8 D_00421A48[];
extern void async_read_manager_update_callback();
extern void dispatch_async_read_cleanup_callback_mode();
extern void dispatch_async_read_tcb_frame_callback();
void dispatch_async_read_request_through_manager(u8 *arg0)
{
    u8 *temp_s0;
    u8 *temp_v0;
    M2C_UNK *update;
    M2C_UNK *cleanup;
    temp_v0 = func_00217720(*((s16 *)(*((u8 **)(arg0 + 0x30)) + 0x1350)), 1);
    if (temp_v0 != 0) {
        update = &async_read_manager_update_callback;
        cleanup = &dispatch_async_read_cleanup_callback_mode;
        *((M2C_UNK **)(temp_v0 + 8)) = update;
        *((M2C_UNK **)(temp_v0 + 0xC)) = cleanup;
        *((s32 *)(temp_v0 + 0x18)) = 0xBF800000;
        temp_s0 = temp_v0 + 0x20;
        memcpy_001256A0(temp_s0, arg0, 0x60);
        vu_copy(temp_s0, arg0);
        vu_copy(temp_s0 + 0x10, arg0 + 0x10);
        *((u8 **)(temp_s0 + 0x44)) =
            register_tcb(&dispatch_async_read_tcb_frame_callback, 0, 0x3700, 0x400, 0x20000, D_00421A48);
        *((u8 **)(*((u8 **)(temp_s0 + 0x44)) + 0x30)) = temp_s0;
        ((M2C_UNK (*)())(*((s32 *)(((u8 *)(&D_004279E0)) + *((s16 *)(temp_s0 + 0x52)) * 4))))(temp_s0);
    }
}
