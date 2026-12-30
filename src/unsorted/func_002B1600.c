#include "m2c_prelude.h"

typedef struct Slot { void *work; s32 unknown_04; s32 unknown_08; u8 unknown_0C[0x1C]; } Slot;
extern Slot D_005713F0[][4];
extern void release_file_work_reference(void *);
void func_002B1600(s32 bank, s32 index, void *work, s32 value)
{
    Slot *slot = &D_005713F0[bank][index];
    if (slot->work != 0) {
        release_file_work_reference(slot->work);
        slot->work = 0;
    }
    slot->work = work;
    slot->unknown_08 = value;
}
