#include "m2c_prelude.h"

void func_00210180(s32 slot, s32 phase);
typedef struct TaskRecord TaskRecord;
void retire_tcb_record(TaskRecord *);
extern void *D_00427A5C;
extern void *g_render_data_base;

void func_00260B50(void *arg0)
{
    s16 temp_a1;
    s32 var_v1;
    if (g_render_data_base != ((void *)0)) {
        var_v1 = *((s32 *)(((s8 *)g_render_data_base) + 0x892C));
    } else {
        var_v1 = 0;
    }
    if (var_v1 != 0) {
        return;
    }
    temp_a1 = *((s16 *)(((s8 *)D_00427A5C) + 0x916));
    switch (temp_a1) {
    case 0:
        func_00210180(*((s32 *)(((s8 *)arg0) + 0x30)), temp_a1);
        *((s16 *)(((s8 *)D_00427A5C) + 0x916)) = 1;
        return;

    case 1:
        retire_tcb_record((TaskRecord *)arg0);
        *((s16 *)(((s8 *)D_00427A5C) + 0x916)) = 2;
        break;
    }
}
