#include "m2c_prelude.h"

typedef struct { u8 pad[0x46]; u16 flags; u8 rest[8]; } Slot;
typedef struct { u8 pad[8]; u32 count; Slot *slots; } SlotTable;
s32 func_0031EBF0(SlotTable *table, s32 wanted, s32 extra)
{
    u32 i;
    s32 found = 0;
    u16 mask = 0x10;
    if (extra != 0)
        mask |= 0x20;
    for (i = 0; i < table->count; i++) {
        if ((mask & table->slots[i].flags) == 0) {
            if (found == wanted)
                return i;
            found++;
        }
    }
    return -1;
}
