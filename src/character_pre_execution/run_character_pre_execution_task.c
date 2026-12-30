#include "m2c_prelude.h"

M2C_UNK consume_pending_character_animation_selection();
extern void (*const D_0041FBA0[])();
extern void (*const D_0041FC54[])();
extern u8 *D_00428160;

void run_character_pre_execution_task(void)
{
    u8 *base;
    u8 *obj;
    s32 i;
    u8 *p;
    base = D_00428160;
    if (*((s32 *)(base + 0x892C)) != 0) {
        return;
    }
    i = 0;
    if (0 < *((s32 *)(base + 0x8918))) {
        p = base;
        do {
            obj = *((u8 **)(p + 0x891C));
            consume_pending_character_animation_selection(obj);
            D_0041FBA0[*((s16 *)(obj + 0xCAC))](obj);
            if (*((s8 *)(obj + 0x133C)) == 0)
                D_0041FC54[0](obj);
            i++;
            p += 4;
        } while (i < *((s32 *)(base + 0x8918)));
    }
}
