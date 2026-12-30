#include "m2c_prelude.h"
typedef void (*TaskCallback)(u8 *);
extern void func_0030B970(u8 *);
extern void retire_tcb_record();
void func_0030B8F0(void *task)
{
    u8 *state = ((u8 *)task) + 0x30;
    u8 *child = *((u8 **)(((u8 *)task) + 0x48));
    if (child == NULL) {
        retire_tcb_record();
        return;
    }
    if (*((s8 *)(child + 0x4)) == 1) {
        *((f32 *)(state + 0xC)) = *((f32 *)(child + 0x10)) - 50.0f;
        (*((u8 **)(state + 0x18)))[0x4] = 2;
        *((TaskCallback *)(((u8 *)task) + 0x1C)) = (func_0030B970 == 0) ? (0) : (func_0030B970);
    }
}
