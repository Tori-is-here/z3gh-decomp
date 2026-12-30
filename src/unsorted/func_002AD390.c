#include "m2c_prelude.h"

typedef struct Slot { void *work; s32 unknown_04; u8 unknown_08[0x10]; } Slot;
extern Slot D_0055FCE0[][10];
extern void release_file_work_reference(void *);
void func_002AD390(s32 bank, s32 index, void *work, s32 value)
{
    Slot *slot = &D_0055FCE0[bank][index];
    if (slot->work != 0) {
        release_file_work_reference(slot->work);
        slot->work = 0;
    }
    slot->work = work;
    slot->unknown_04 = value;
}
